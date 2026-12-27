const assert = require('node:assert/strict')
const {adc, pwm, trace} = require('./model')
for (const bits of [3, 8, 10, 12]) {
  let last = -1
  for (let mv = 0; mv <= 3300; mv++) {
    const {code, binary} = adc(mv, bits)
    assert.ok(code >= last && code < 2 ** bits)
    assert.equal(binary.length, bits)
    assert.equal(parseInt(binary, 2), code)
    last = code
  }
  assert.equal(last, 2 ** bits - 1)
  assert.equal(adc(0, bits).code, 0)
  assert.equal(adc(1650, bits).code, 2 ** (bits-1))
}
assert.deepEqual(pwm(1000, 50), {period:1000, high:500, average:1.65})
assert.equal(trace(200, 25), 'M0 30 H150 V150 H600')
assert.equal(trace(1000, 0), 'M0 150 H600')
assert.equal(trace(1000, 100), 'M0 30 H600')
for (let hz = 200; hz <= 2000; hz += 50) {
  assert.equal(pwm(hz, 50).average, 1.65)
  assert.ok(trace(hz, 50).endsWith('H600'))
}
console.log('ADC sweeps, PWM timing and trace checks passed')
