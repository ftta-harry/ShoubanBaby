# ShoubanBaby

守伴 Baby 婴儿陪伴摄像头原型项目。

## 打开项目

在 VS Code 中打开根目录的 `ShoubanBaby.code-workspace`。

## 编译

```bash
cd firmware
./build.sh
```

## 烧录

连接 ESP32-S3-CAM 后执行：

```bash
../.pio-venv/bin/pio run -t upload
```

## 目录

- `src/main.cpp` 主程序
- `include/config.h` GPIO 和功能参数
- `platformio.ini` PlatformIO 配置
- `BRINGUP.md` 首次上电验证流程
- `project.json` 项目元数据
