"""
Fail the build if the firmware image does not fit in the app partition.

The size check that PlatformIO does is based on the sections in the ELF file
and reports a size that is lower than the real image, so an image that is too
large for the partition will still build and upload without any error. The
bootloader will then refuse to start it and the device ends up in a boot loop.

The partition table is the one used by the target being built, so this works
for every environment without any configuration. Nothing is deleted, the build
step just fails.
"""
Import("env")
import csv
import os


def partition_table(env):
    """Return the path to the partition table used by this target, or None."""
    # Set by the espressif32 platform for the table that is actually flashed
    path = env.get("PARTITIONS_TABLE_CSV")
    if path:
        return env.subst(str(path))

    name = env.GetProjectOption("board_build.partitions", None) or env.BoardConfig().get(
        "build.partitions", None
    )
    if not name:
        return None

    name = name.split("#")[0].split(";")[0].strip()
    for base in (env.subst("$PROJECT_DIR"), os.getcwd()):
        candidate = os.path.join(base, name)
        if os.path.exists(candidate):
            return candidate
    return name


def smallest_app_partition(path):
    """Return the size of the smallest app partition (all OTA slots must fit)."""
    sizes = []
    with open(path, newline="") as f:
        for row in csv.reader(f):
            row = [col.split("#")[0].strip() for col in row]
            if len(row) < 5 or row[1] != "app":
                continue
            sizes.append(int(row[4], 0))
    return min(sizes) if sizes else None


def check_size(source, target, env):
    path = partition_table(env)

    if not path:
        return  # No partition table (ESP8266) or the default one is used

    if not os.path.exists(path):
        print("Size check: Partition table %s not found, skipping" % path)
        return

    limit = smallest_app_partition(path)
    if not limit:
        print("Size check: No app partition in %s, skipping" % path)
        return

    size = os.path.getsize(str(target[0]))
    free = limit - size

    if free < 0:
        print(
            "Error: Firmware image is %d bytes but the app partition in %s is %d "
            "bytes, the image is %d bytes too large and will not boot."
            % (size, os.path.basename(path), limit, -free)
        )
        return 1

    print(
        "Size check: Firmware image is %d bytes, %d bytes free in app partition (%s)"
        % (size, free, os.path.basename(path))
    )


env.AddPostAction("$BUILD_DIR/${PROGNAME}.bin", check_size)
