import { describe, it, expect, beforeEach, vi } from 'vitest'
import { mount, flushPromises } from '@vue/test-utils'
import GyroAxisCalibrationFragment from '../GyroAxisCalibrationFragment.vue'
import { config } from '@/modules/pinia'

const ZERO = { nx: 0, ny: 0, nz: 0, bx: 0, by: 0, bz: 0 }

const mountFragment = () => mount(GyroAxisCalibrationFragment)
const button = (wrapper, text) => wrapper.findAll('button').find((b) => b.text().includes(text))

describe('GyroAxisCalibrationFragment', () => {
  beforeEach(() => {
    Object.assign(config.gyro_calibration_data, ZERO)
    config.gyro_type = 2 // Factory calibrated, no offsets needed
    config.saveAll = vi.fn(async () => true)
  })

  it('shows that no calibration is active and has no wizard open', () => {
    const wrapper = mountFragment()
    expect(wrapper.text()).toContain('Axis calibration')
    expect(wrapper.text()).toContain('No axis calibration')
    expect(wrapper.find('.modal').exists()).toBe(false)
    expect(button(wrapper, 'Clear gyro axis calibration').attributes('disabled')).toBeDefined()
  })

  it('opens the wizard and closes it again', async () => {
    const wrapper = mountFragment()
    await button(wrapper, 'Calibrate gyro axis').trigger('click')
    expect(wrapper.find('.modal').exists()).toBe(true)
    expect(wrapper.text()).toContain('Step 1 of 3')

    await button(wrapper, 'Cancel').trigger('click')
    await flushPromises()
    expect(wrapper.find('.modal').exists()).toBe(false)
  })

  it('cannot be started when the gyro needs calibration and is not calibrated', async () => {
    config.gyro_type = 1
    Object.assign(config.gyro_calibration_data, { ax: 0, ay: 0, az: 0, gx: 0, gy: 0, gz: 0 })
    const wrapper = mountFragment()
    await flushPromises()

    expect(wrapper.text()).toContain('must be calibrated')
    expect(button(wrapper, 'Calibrate gyro axis').attributes('disabled')).toBeDefined()

    // Works when the offsets exist (new mount, the test store is not reactive)
    config.gyro_calibration_data.ax = 5
    const calibrated = mountFragment()
    await flushPromises()
    expect(calibrated.text()).not.toContain('must be calibrated')
    expect(button(calibrated, 'Calibrate gyro axis').attributes('disabled')).toBeUndefined()
    config.gyro_calibration_data.ax = 0
  })

  it('clears the axis calibration without saving', async () => {
    Object.assign(config.gyro_calibration_data, { nx: 0, ny: 1, nz: 0, bx: 0.1, by: 0, bz: 0 })
    const wrapper = mountFragment()
    expect(wrapper.text()).toContain('Axis calibration active')

    await button(wrapper, 'Clear gyro axis calibration').trigger('click')
    expect(config.gyro_calibration_data).toMatchObject(ZERO)
    expect(config.saveAll).not.toHaveBeenCalled()
  })
})
