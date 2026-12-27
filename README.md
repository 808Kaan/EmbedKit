# EmbedLab

Explore embedded systems in your browser before your ESP32 arrives. Move a virtual voltage slider and follow the signal from an ADC register to an LED.

**[Download the lab](https://github.com/808Kaan/EmbedLab/archive/refs/heads/main.zip)** · Extract the folder and open **index.html**. Works offline with no dependencies.

## First experiment

1. Select 3 bits. Sweep from 0 to 3.3 V and watch the binary code change in eight steps.
2. Set the input to 1.650 V. The code is 4 of 7, so the LED runs at 57.14% duty. At 12 bits the same input gives 2048 of 4095, about 50.01%.
3. Uncheck **Drive PWM from ADC**. Set duty to 50% and double the frequency from 1 to 2 kHz. High time drops from 500 to 250 µs while mean voltage stays at 1.65 V.

## Signal model

The ideal ADC uses equal bins of width 3300 mV / 2ⁿ and saturates at the largest unsigned code. PWM maps that code linearly to duty. The scope shows a fixed 5 ms window and the LED illustrates average drive.

This teaching model omits chip-specific attenuation, calibration, noise and PWM timer constraints. It does not emulate firmware or measure a physical board.

## Development

Run `node test.js` to sweep all integer millivolt inputs at four resolutions and check waveform timing. The math lives in **model.js** and DOM updates in **app.js**.

Next labs: GPIO pull-ups and debounce, UART frames, timer interrupts.

Built with AI assistance.
