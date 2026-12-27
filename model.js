function pwm(hz, duty) {
  const period = 1000000 / hz
  return { period, high: period * duty / 100, average: 3.3 * duty / 100 }
}

// Five milliseconds across 600 SVG units. Draw edges exactly, even for narrow pulses.
function trace(hz, duty) {
  if (duty === 0 || duty === 100) return 'M0 ' + (duty ? 30 : 150) + ' H600'
  const width = 120000 / hz
  let path = 'M0 30'
  for (let x = 0; x < 600; x += width) {
    const edge = x + width * duty / 100
    if (edge >= 600) return path + ' H600'
    path += ' H' + edge + ' V150 H' + Math.min(x + width, 600)
    if (x + width < 600) path += ' V30'
  }
  return path
}

function adc(mv, bits) {
  const levels = 2 ** bits
  const code = Math.max(0, Math.min(levels - 1, Math.floor(mv * levels / 3300)))
  return { code, step: 3300 / levels, binary: code.toString(2).padStart(bits, '0') }
}
if (typeof module !== 'undefined') module.exports = {pwm, trace, adc}
