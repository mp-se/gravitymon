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
  <div class="container">
    <p></p>
    <p class="h3">{{ t('tools.title') }}</p>
    <hr />

    <template v-if="global.ui.enableVoltageFragment">
      <VoltageFragment></VoltageFragment>

      <div class="row gy-4">
        <p></p>
        <hr />
      </div>
    </template>

    <div class="col-md-12" v-if="status.sd_mounted">
      <BsInputRadio
        v-model="fileSystem"
        :options="fileSystemOptions"
        :label="t('tools.select_file_system')"
        width=""
      ></BsInputRadio>
    </div>
    <hr v-if="status.sd_mounted" />

    <template v-if="fileSystem == 0">
      <ListFilesFragment type="fs"></ListFilesFragment>
      <div class="row gy-4">
        &nbsp;
        <hr />
      </div>
      <AdvancedFilesFragment v-if="!hideAdvanced" type="fs"></AdvancedFilesFragment>

      <div class="row gy-4" v-if="!hideAdvanced">
        &nbsp;
        <hr />
      </div>
    </template>

    <template v-else>
      <ListFilesFragment type="sd"></ListFilesFragment>
      <div class="row gy-4">
        &nbsp;
        <hr />
      </div>
      <AdvancedFilesFragment v-if="!hideAdvanced" type="sd"></AdvancedFilesFragment>

      <div class="row gy-4" v-if="!hideAdvanced">
        &nbsp;
        <hr />
      </div>
    </template>

    <div class="row gy-4" v-if="hideAdvanced">
      <div class="col-md-2">
        <button
          @click="enableAdvanced()"
          type="button"
          class="btn btn-secondary"
          :disabled="global.disabled"
        >
          <span
            class="spinner-border spinner-border-sm"
            role="status"
            aria-hidden="true"
            v-show="global.disabled"
          ></span>
          &nbsp;{{ t('tools.enable_advanced') }}
        </button>
      </div>
    </div>

    <EnableCorsFragment v-if="!hideAdvanced"></EnableCorsFragment>
  </div>
</template>

<script setup>
import { ref, computed } from 'vue'
import { useI18n } from 'vue-i18n'
import { global, status } from '@/modules/pinia'

const { t } = useI18n()
const hideAdvanced = ref(true)
const fileSystem = ref(0)

const fileSystemOptions = computed(() => [
  { label: t('tools.internal_flash'), value: 0 },
  { label: t('tools.secure_digital'), value: 1 }
])

function enableAdvanced() {
  hideAdvanced.value = !hideAdvanced.value
}
</script>
