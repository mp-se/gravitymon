<!--
  GravityMon
  Copyright (c) 2021-2026 Magnus

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  Alternatively, this software may be used under the terms of a
  commercial license. See LICENSE_COMMERCIAL for details.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <https://www.gnu.org/licenses/>.
-->
<template>
  <div class="row gy-2">
    <div class="col-md-12">
      <hr />
      <p class="h5">{{ t('device_gyro.axis_title') }}</p>
      <p class="mb-1">{{ t('device_gyro.axis_intro') }}</p>
      <p class="mb-1">
        <span class="badge" :class="calibrated ? 'text-bg-success' : 'text-bg-warning'">
          {{ calibrated ? t('device_gyro.axis_active') : t('device_gyro.axis_not_active') }}
        </span>
        <span v-if="calibrated" class="ms-2 small font-monospace">{{ currentValues }}</span>
      </p>
    </div>

    <div class="col-md-12">
      <div class="alert alert-warning mb-0" role="alert">
        {{ t('device_gyro.axis_warning') }}
      </div>
    </div>

    <div class="col-md-12" v-if="!deviceCalibrated">
      <div class="alert alert-warning mb-0" role="alert">
        {{ t('device_gyro.axis_need_calibration') }}
      </div>
    </div>

    <div class="col-md-12">
      <button
        type="button"
        class="btn btn-secondary"
        :disabled="!canStart"
        @click="showWizard = true"
      >
        <span
          class="spinner-border spinner-border-sm"
          role="status"
          aria-hidden="true"
          v-show="global.disabled"
        ></span>
        &nbsp;{{ t('device_gyro.axis_start') }}</button
      >&nbsp;

      <button
        type="button"
        class="btn btn-secondary"
        :disabled="global.disabled || !calibrated"
        @click="clearAxis"
      >
        <span
          class="spinner-border spinner-border-sm"
          role="status"
          aria-hidden="true"
          v-show="global.disabled"
        ></span>
        &nbsp;{{ t('device_gyro.axis_clear') }}
      </button>
    </div>
  </div>

  <GyroAxisWizardFragment
    v-if="showWizard"
    :readings="readings"
    :reading-delay="readingDelay"
    @close="showWizard = false"
  />
</template>

<script setup>
import { ref, computed } from 'vue'
import { useI18n } from 'vue-i18n'
import { global, config, status } from '@/modules/pinia'
import { isGyroAxisCalibrated } from '@/modules/gyroAxis'
import { isGyroCalibrated } from '@/modules/utils'
import GyroAxisWizardFragment from '@/fragments/GyroAxisWizardFragment.vue'

const { t } = useI18n()

// Passed on to the wizard
defineProps({
  readings: { type: Number, default: 5 },
  readingDelay: { type: Number, default: 300 }
})

const showWizard = ref(false)

const calibrated = computed(() => isGyroAxisCalibrated(config.gyro_calibration_data))

const currentValues = computed(() => {
  const c = config.gyro_calibration_data
  return `n=(${c.nx}, ${c.ny}, ${c.nz}) b=(${c.bx}, ${c.by}, ${c.bz})`
})

// The axis calibration is made on top of the sensor offsets, so a gyro that
// needs calibration (MPU6050, gyro_type 1) must be calibrated first. Other
// gyros are calibrated from the factory.
const deviceCalibrated = computed(() => config.gyro_type != 1 || isGyroCalibrated())

const canStart = computed(
  () =>
    !global.disabled &&
    deviceCalibrated.value &&
    status.self_check.gyro_connected &&
    !status.wifi_setup
)

// The Save button on the page stores the change on the device
const clearAxis = () => {
  global.clearMessages()
  Object.assign(config.gyro_calibration_data, { nx: 0, ny: 0, nz: 0, bx: 0, by: 0, bz: 0 })
}
</script>
