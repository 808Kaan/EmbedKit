const el = id => document.getElementById(id)
const value = id => Number(el(id).value)
const show = (id, text) => { el(id).textContent = text }

function update() {
  const bits = value('bits')
  const input = adc(value('mv'), bits)
  const max = 2 ** bits - 1
  show('volts', (value('mv') / 1000).toFixed(3) + ' V')
  show('code', input.code + ' / ' + max + ' · ' + input.step.toFixed(3) + ' mV per step')
  el('binary').replaceChildren(...Array.from(input.binary, digit => {
    const box = document.createElement('span')
    box.textContent = digit
    if (digit === '1') box.className = 'on'
    return box
  }))

  const linked = el('link').checked
  el('duty').disabled = linked
  const duty = linked ? input.code / max * 100 : value('duty')
  if (linked) el('duty').value = duty
  const freq = value('freq')
  const wave = pwm(freq, duty)
  show('ratio', duty.toFixed(2) + '%')
  show('hz', freq + ' Hz')
  show('period', wave.period.toFixed(2) + ' µs')
  show('high', wave.high.toFixed(2) + ' µs')
  show('mean', wave.average.toFixed(3) + ' V')
  el('signal').setAttribute('d', trace(freq, duty))
  el('led').style.opacity = duty / 100
}
const form = document.querySelector('form')
form.oninput = update
form.onreset = () => requestAnimationFrame(update)
update()
