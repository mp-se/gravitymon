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
  <div
    class="modal fade show d-block"
    tabindex="-1"
    aria-labelledby="gyroAxisWizardLabel"
    aria-hidden="true"
  >
    <div class="modal-dialog modal-lg modal-dialog-centered modal-dialog-scrollable">
      <div class="modal-content">
        <div class="modal-header">
          <h1 class="modal-title fs-5" id="gyroAxisWizardLabel">
            {{ t('device_gyro.axis_wizard_title') }}
          </h1>
          <span class="ms-auto small text-muted">{{
            t('device_gyro.axis_step_of', { n: step, total: STEPS })
          }}</span>
        </div>

        <div class="modal-body">
          <!-- Step 1: positions on a level table -->
          <template v-if="step == 1">
            <p class="h6">{{ t('device_gyro.axis_s1_title') }}</p>
            <p>{{ t('device_gyro.axis_s1_text', { min: minSamples }) }}</p>
          </template>

          <!-- Step 2: readings with the device turned around -->
          <template v-if="step == 2">
            <p class="h6">{{ t('device_gyro.axis_s2_title') }}</p>
            <p>{{ t('device_gyro.axis_s2_text') }}</p>
          </template>

          <!-- Step 3: result -->
          <template v-if="step == 3">
            <p class="h6">{{ t('device_gyro.axis_s3_title') }}</p>

            <template v-if="fit && fit.success">
              <ul class="list-unstyled small">
                <li>
                  {{ t('device_gyro.axis_result_misalignment') }}:
                  <b>{{ fit.misalignment.toFixed(2) }}&deg;</b>
                </li>
                <li>
                  {{ t('device_gyro.axis_result_spread') }}:
                  <b
                    >{{ fit.spreadBefore.toFixed(2) }}&deg; &rarr;
                    {{ fit.spreadAfter.toFixed(2) }}&deg;</b
                  >
                </li>
                <li>
                  {{ t('device_gyro.axis_result_bias') }}:
                  <b
                    >{{ fit.calibration.bx.toFixed(4) }}, {{ fit.calibration.by.toFixed(4) }},
                    {{ fit.calibration.bz.toFixed(4) }}</b
                  >
                </li>
                <li>
                  {{ t('device_gyro.axis_result_radius') }}: <b>{{ fit.radius.toFixed(4) }}</b>
                </li>
                <li v-if="fit.slope !== null">
                  {{ t('device_gyro.axis_result_slope') }}: <b>{{ fit.slope.toFixed(2) }}&deg;</b>
                </li>
              </ul>
              <div class="alert alert-success" role="alert">
                {{ t('device_gyro.axis_s3_ready') }}
              </div>
              <div class="alert alert-warning" role="alert">
                {{ t('device_gyro.axis_warning') }}
              </div>
            </template>
            <div v-else class="alert alert-warning" role="alert">
              {{ fit ? t('device_gyro.axis_err_' + fit.error) : '' }}
            </div>
          </template>

          <div class="alert alert-warning" role="alert" v-if="message">{{ message }}</div>

          <div class="table-responsive" v-if="samples.length">
            <table class="table table-sm align-middle mb-0">
              <thead>
                <tr>
                  <th scope="col">#</th>
                  <th scope="col">{{ t('device_gyro.axis_col_direction') }}</th>
                  <th scope="col">X</th>
                  <th scope="col">Y</th>
                  <th scope="col">Z</th>
                  <template v-if="step == 3">
                    <th scope="col">{{ t('device_gyro.axis_col_before') }}</th>
                    <th scope="col">{{ t('device_gyro.axis_col_after') }}</th>
                  </template>
                  <th scope="col" v-else></th>
                </tr>
              </thead>
              <tbody>
                <tr v-for="(s, i) in samples" :key="i">
                  <td>{{ i + 1 }}</td>
                  <td>
                    {{
                      s.group
                        ? t('device_gyro.axis_direction_b')
                        : t('device_gyro.axis_direction_a')
                    }}
                  </td>
                  <td>{{ s.x.toFixed(4) }}</td>
                  <td>{{ s.y.toFixed(4) }}</td>
                  <td>{{ s.z.toFixed(4) }}</td>
                  <template v-if="step == 3">
                    <td>{{ before(i) }}</td>
                    <td>{{ after(i) }}</td>
                  </template>
                  <td v-else>
                    <button
                      v-if="s.group == step - 1"
                      type="button"
                      class="btn btn-sm btn-outline-secondary"
                      :disabled="busy"
                      :aria-label="t('device_gyro.axis_remove_sample')"
                      @click="samples.splice(i, 1)"
                    >
                      &times;
                    </button>
                  </td>
                </tr>
              </tbody>
            </table>
          </div>

          <p class="small text-muted mt-2 mb-0" v-if="step == 1">
            {{ t('device_gyro.axis_readings', { n: samplesA, min: minSamples }) }}
          </p>
          <p class="small text-muted mt-2 mb-0" v-if="step == 2">
            {{ t('device_gyro.axis_readings_flipped', { n: samplesB }) }}
          </p>
        </div>

        <div class="modal-footer">
          <button type="button" class="btn btn-secondary me-auto" :disabled="busy" @click="cancel">
            {{ t('device_gyro.axis_cancel') }}
          </button>

          <button
            type="button"
            class="btn btn-secondary"
            v-if="step < 3"
            :disabled="!canCapture"
            @click="capture(step - 1)"
          >
            <span
              class="spinner-border spinner-border-sm"
              role="status"
              aria-hidden="true"
              v-show="busy"
            ></span>
            &nbsp;{{ t('device_gyro.axis_take_reading') }}
          </button>

          <button
            type="button"
            class="btn btn-secondary"
            v-if="step > 1"
            :disabled="busy"
            @click="back"
          >
            {{ t('device_gyro.axis_back') }}
          </button>

          <button
            type="button"
            class="btn btn-primary"
            v-if="step < 3"
            :disabled="busy || (step == 1 && samplesA < minSamples)"
            @click="next"
          >
            {{ step == 2 && !samplesB ? t('device_gyro.axis_skip') : t('device_gyro.axis_next') }}
          </button>

          <button type="button" class="btn btn-primary" v-if="step == 3" @click="done">
            {{ t('device_gyro.axis_done') }}
          </button>
        </div>
      </div>
    </div>
  </div>
  <div class="modal-backdrop fade show"></div>
</template>

<script setup>
import { ref, computed } from 'vue'
import { useI18n } from 'vue-i18n'
import { global, config, status } from '@/modules/pinia'
import { fitGyroAxis, MIN_SAMPLES } from '@/modules/gyroAxis'
import { logError, logInfo } from '@mp-se/espframework-ui-components'

const { t } = useI18n()
const emit = defineEmits(['close'])

// Number of readings that are averaged for one position and the delay between
// them, the device updates the gyro value every 200ms in configuration mode.
const props = defineProps({
  readings: { type: Number, default: 5 },
  readingDelay: { type: Number, default: 300 }
})

// Max difference in g between the readings for one position
const MAX_NOISE = 0.01
const STEPS = 3

const minSamples = MIN_SAMPLES
const step = ref(1)
const samples = ref([])
const busy = ref(false)
const message = ref('')

const samplesA = computed(() => samples.value.filter((s) => !s.group).length)
const samplesB = computed(() => samples.value.filter((s) => s.group).length)

const canCapture = computed(
  () => !busy.value && !global.disabled && status.self_check.gyro_connected && !status.wifi_setup
)

const fit = computed(() => {
  if (!samples.value.length) return null
  return fitGyroAxis(samples.value, config.gyro_swap_xy)
})

const before = (i) => (fit.value && fit.value.success ? fit.value.anglesBefore[i].toFixed(2) : '-')
const after = (i) => (fit.value && fit.value.success ? fit.value.anglesAfter[i].toFixed(2) : '-')

const capture = async (group) => {
  message.value = ''
  busy.value = true

  try {
    const list = []

    for (let i = 0; i < props.readings; i++) {
      if (i) await new Promise((r) => setTimeout(r, props.readingDelay))

      const res = await status.getGyro()

      if (!res.success || res.data.ax === undefined) {
        message.value = t('device_gyro.axis_err_read')
        return
      }

      if (!res.data.valid) {
        message.value = t('device_gyro.axis_err_moving')
        return
      }

      list.push([Number(res.data.ax), Number(res.data.ay), Number(res.data.az)])
    }

    const mean = [0, 1, 2].map((k) => list.reduce((s, p) => s + p[k], 0) / list.length)
    const noise = Math.max(
      ...list.map((p) => Math.max(...[0, 1, 2].map((k) => Math.abs(p[k] - mean[k]))))
    )

    if (noise > MAX_NOISE) {
      message.value = t('device_gyro.axis_err_moving')
      return
    }

    logInfo('GyroAxisWizardFragment.capture()', mean)
    samples.value.push({ x: mean[0], y: mean[1], z: mean[2], group: group })
  } catch (err) {
    logError('GyroAxisWizardFragment.capture()', err)
    message.value = t('device_gyro.axis_err_read')
  } finally {
    busy.value = false
  }
}

const next = () => {
  message.value = ''
  step.value++

  // A good result is applied to the configuration when the result is shown, the
  // Save button on the page stores it on the device like all other settings.
  if (step.value == STEPS && fit.value && fit.value.success) {
    Object.assign(config.gyro_calibration_data, fit.value.calibration)
  }
}

const back = () => {
  message.value = ''
  step.value--
}

const cancel = () => emit('close')
const done = () => emit('close')
</script>

<style scoped>
.modal {
  z-index: 1050;
}
.modal-backdrop {
  z-index: 1040;
}
</style>
