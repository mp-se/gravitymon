import { describe, it, expect, beforeEach, vi } from 'vitest'
import { mount, flushPromises } from '@vue/test-utils'
import GyroAxisWizardFragment from '../GyroAxisWizardFragment.vue'
import { config, status } from '@/modules/pinia'

const ZERO = { nx: 0, ny: 0, nz: 0, bx: 0, by: 0, bz: 0 }

// Device on a table, sensor mounted 2.5 degrees off around X with a bias
const reading = (rollDeg, flipped = false) => {
  const r = (rollDeg * Math.PI) / 180
  const m = (2.5 * Math.PI) / 180
  const slope = ((flipped ? -1 : 1) * Math.PI) / 180
  const g = [Math.sin(r) * Math.cos(slope), Math.sin(slope), Math.cos(r) * Math.cos(slope)]
  return {
    angle: 0,
    valid: true,
    ax: (g[0] + 0.03).toFixed(5),
    ay: (g[1] * Math.cos(m) - g[2] * Math.sin(m) - 0.02).toFixed(5),
    az: (g[1] * Math.sin(m) + g[2] * Math.cos(m) + 0.05).toFixed(5)
  }
}

const mountWizard = () =>
  mount(GyroAxisWizardFragment, { props: { readings: 2, readingDelay: 0 } })

const button = (wrapper, text) => wrapper.findAll('button').find((b) => b.text().includes(text))

const click = async (wrapper, text) => {
  await button(wrapper, text).trigger('click')
  await flushPromises()
  await new Promise((r) => setTimeout(r, 5))
  await flushPromises()
}

const takeReading = async (wrapper, roll, flipped = false) => {
  status.getGyro = vi.fn(async () => ({ success: true, data: reading(roll, flipped) }))
  await click(wrapper, 'Take reading')
}

const levelReadings = async (wrapper) => {
  for (const roll of [0, 90, 180, 270]) await takeReading(wrapper, roll)
}

describe('GyroAxisWizardFragment', () => {
  beforeEach(() => {
    Object.assign(config.gyro_calibration_data, ZERO)
    config.gyro_swap_xy = false
    config.saveAll = vi.fn(async () => true)
  })

  it('starts at step 1 and cannot continue without enough readings', async () => {
    const wrapper = mountWizard()
    expect(wrapper.text()).toContain('Step 1 of 3')
    expect(wrapper.text()).toContain('Level positions')
    expect(button(wrapper, 'Back')).toBeUndefined()
    expect(button(wrapper, 'Next').attributes('disabled')).toBeDefined()

    await takeReading(wrapper, 0)
    await takeReading(wrapper, 90)
    expect(wrapper.findAll('tbody tr')).toHaveLength(2)
    expect(button(wrapper, 'Next').attributes('disabled')).toBeDefined()
    expect(config.gyro_calibration_data.ny).toBe(0)

    await takeReading(wrapper, 180)
    expect(button(wrapper, 'Next').attributes('disabled')).toBeUndefined()
  })

  it('can skip step 2 and applies the result in step 3 without saving', async () => {
    const wrapper = mountWizard()
    await levelReadings(wrapper)
    await click(wrapper, 'Next')

    expect(wrapper.text()).toContain('Step 2 of 3')
    expect(wrapper.text()).toContain('Reverse direction (optional)')
    expect(button(wrapper, 'Skip')).toBeDefined()
    // Nothing is applied until the result is shown
    expect(config.gyro_calibration_data.ny).toBe(0)

    await click(wrapper, 'Skip')

    expect(wrapper.text()).toContain('Step 3 of 3')
    expect(wrapper.text()).toContain('Sensor misalignment')
    expect(wrapper.findAll('tbody tr')).toHaveLength(4)

    const c = config.gyro_calibration_data
    expect(c.ny).toBeGreaterThan(0.99)
    expect(Math.hypot(c.nx, c.ny, c.nz)).toBeCloseTo(1, 4)
    // The simulated table slopes one degree which ends up in the bias along
    // the axis when there are no reverse readings.
    expect(c.bx).toBeCloseTo(0.03, 3)
    expect(c.bz).toBeCloseTo(0.05, 2)

    // The Save button on the page stores it, not the wizard
    expect(config.saveAll).not.toHaveBeenCalled()
  })

  it('uses reverse readings to remove the table slope', async () => {
    const wrapper = mountWizard()
    await levelReadings(wrapper)
    await click(wrapper, 'Next')
    for (const roll of [0, 120, 240]) await takeReading(wrapper, roll, true)

    // Skip is replaced by Next when there are readings
    expect(button(wrapper, 'Skip')).toBeUndefined()
    await click(wrapper, 'Next')

    expect(wrapper.findAll('tbody tr')).toHaveLength(7)
    expect(wrapper.text()).toContain('Table slope')
    expect(config.gyro_calibration_data.by).toBeCloseTo(-0.02, 3)
  })

  it('can go back and shows before and after in the result', async () => {
    const wrapper = mountWizard()
    await levelReadings(wrapper)
    await click(wrapper, 'Next')
    await click(wrapper, 'Skip')
    expect(wrapper.text()).toContain('Angle before')

    await click(wrapper, 'Back')
    expect(wrapper.text()).toContain('Step 2 of 3')
    expect(wrapper.text()).not.toContain('Angle before')
    await click(wrapper, 'Back')
    expect(wrapper.text()).toContain('Step 1 of 3')
  })

  it('does not apply a result that does not fit', async () => {
    const wrapper = mountWizard()
    // The same position over and over, no spread
    for (let i = 0; i < 3; i++) await takeReading(wrapper, 0)
    await click(wrapper, 'Next')
    await click(wrapper, 'Skip')

    expect(wrapper.text()).toContain('Step 3 of 3')
    expect(wrapper.text()).not.toContain('Sensor misalignment')
    expect(wrapper.find('.alert-warning').exists()).toBe(true)
    expect(config.gyro_calibration_data.ny).toBe(0)
  })

  it('closes with Cancel and Done', async () => {
    const wrapper = mountWizard()
    await click(wrapper, 'Cancel')
    expect(wrapper.emitted('close')).toHaveLength(1)

    await levelReadings(wrapper)
    await click(wrapper, 'Next')
    await click(wrapper, 'Skip')
    await click(wrapper, 'Done')
    expect(wrapper.emitted('close')).toHaveLength(2)
  })

  it('rejects a reading when the device is moving', async () => {
    const wrapper = mountWizard()
    status.getGyro = vi.fn(async () => ({
      success: true,
      data: { ...reading(0), valid: false }
    }))
    await click(wrapper, 'Take reading')

    expect(wrapper.find('table').exists()).toBe(false)
    expect(wrapper.text()).toContain('The device is moving')
  })

  it('reports firmware without support for axis calibration', async () => {
    const wrapper = mountWizard()
    status.getGyro = vi.fn(async () => ({ success: true, data: { angle: 45 } }))
    await click(wrapper, 'Take reading')

    expect(wrapper.find('table').exists()).toBe(false)
    expect(wrapper.text()).toContain('Failed to read the gyro')
  })

  it('removes a single reading', async () => {
    const wrapper = mountWizard()
    await takeReading(wrapper, 0)
    await takeReading(wrapper, 90)
    await wrapper.find('tbody button').trigger('click')
    expect(wrapper.findAll('tbody tr')).toHaveLength(1)
  })
})
