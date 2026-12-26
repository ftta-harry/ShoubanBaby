# Mobility controller

Independent controller for the wheeled base. Planned responsibilities include encoder acquisition, wheel-speed PID, motor current limits, odometry and the emergency-stop state machine.

The module should communicate with `main_controller` over CAN or RS485. Motor and battery ratings must be confirmed before selecting the driver and power stage.
