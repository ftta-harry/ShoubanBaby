# ShoubanBaby modular projects

- `main_controller` holds the ESP32-S3 camera, audio, sensor, display and web/API firmware.
- `mobility_controller` is the independent wheel and encoder controller.
- `leg_module` is the optional leg and servo controller.
- `ai_module` is the replaceable Linux SBC for local speech and vision models.
- `../shared/protocol` documents the module bus contract.

The top-level firmware files remain as a compatibility copy for the first prototype.
