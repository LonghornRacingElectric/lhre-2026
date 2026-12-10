# Vehicle Control Unit (VCU) Firmware and Model

The Vehicle Control Unit (VCU) manages the car's state and rules requirements. It also manages the entire torque path between
digitized driver pedal inputs and outputs.

VCU Firmware will live in the `VCU/firmware` directory, while the model files will be located in the `VCU/model` directory.

This directory can be recursively built by running `bazel build //VCU/...`. Additionally, the generated files will be placed in the `bazel-bin/VCU/` directory.

The firmware target is `//VCU/firmware:vcu_firmware_2026`.

Model firmware target: `//VCU/model:vcu_model_2026`.

## USB serial diagnostics

After flashing, connect the VCU USB data port and open its USB CDC serial port
in a serial terminal (115200 baud is fine; USB CDC does not use the baud rate
for transport). Periodic diagnostics print only steering data at approximately
10 Hz. Existing CAN initialization messages may appear at startup.

Each `STEER` row contains raw ADC count (`adc`), conversion validity (`valid`),
ADC voltage (`adc_V`), reconstructed sensor voltage (`sensor_V`), wrapped sensor
percentage (`sensor_pct`), and calibrated steering angle (`angle_deg`). The
sensor percentage uses the existing wrapped mapping and can be negative. If
`valid=0`, the values are retained from the last successful conversion.

The steering angle is centered and sign-corrected for both serial and CAN:
`angle_deg = -(previous_angle_deg + 122.5)`. The previous reading of -122.5°
therefore becomes 0° with the wheels centered; left turns are negative and
right turns are positive. `STEERING_CENTER_READING_DEG` and
`STEERING_DIRECTION_SIGN` define this calibration in `app_freertos.c`.
The corrected angle is then wrapped into [-180°, +180°] for both serial and
CAN, so -240° becomes +120° (and +240° becomes -120°).

`VCU_DEBUG_PERIOD_MS` in `firmware/Core/Src/app_freertos.c` controls the interval
between steering rows (100 ms by default).

The CubeMX default task is the sole owner of `MX_USB_Device_Init()` and signals
the system task before logging starts. Logging uses a nonblocking queue and a
private USB transmit buffer; messages are dropped if USB is disconnected or
busy. Logging resumes on later rows after reconnection.

Bench checks: verify one USB enumeration at startup, vary steering to check
units/range, and unplug/reconnect USB while monitoring continued CAN operation.
Hardware timing and reconnection behavior require an on-board check.
