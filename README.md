# 鲜序 AI 智能保鲜收纳盒

**AI Smart Food Storage Box · ESP32-S3 课程原型**

本仓库只收录当前可运行的**底座热点网页版与盒子固件**，以及课程 PPT、成品接线参考图和演示视频。手机直接连接底座 Wi-Fi 查看温度、气压和食材日期记录；展示时两块 ESP32-S3 分别经 USB 由充电宝供电，不需要电脑或公网。

## 运行效果

- 盒子板读取 DS18B20 温度和 BMP280 绝对气压，经 UART 发给底座板。
- 底座提供 `Xianxu-Box` 热点和手机网页，页面包含首页、记录、设备、说明。
- 用户填写食材名称和计划食用日期；距离日期至少 2 天亮绿灯、剩 1 天亮黄灯、当天及之后亮红灯。灯色是**日期提醒**，不代表传感器判断食材是否变质。
- 外置手持抽气泵经盒盖单向阀手动抽气；现有固件不控制气泵，密封保压效果仍需进一步验证。

## 文件

| 路径 | 作用 |
| --- | --- |
| [`software/esp32/base/BaseDateHallOffline.ino`](software/esp32/base/BaseDateHallOffline.ino) | 底座热点、网页接口、日期与串口逻辑 |
| [`software/esp32/base/page.html`](software/esp32/base/page.html) | 手机网页源文件 |
| [`software/esp32/base/Page.h`](software/esp32/base/Page.h) | 网页嵌入固件的生成文件；烧录时需与底座 `.ino` 同目录 |
| [`software/esp32/base/build_page.ps1`](software/esp32/base/build_page.ps1) | 修改网页后重新生成 `Page.h` |
| [`software/esp32/box/BoxSendLed.ino`](software/esp32/box/BoxSendLed.ino) | 传感器采集、板间串口发送、三色灯控制 |
| [`hardware/circuit_diagram/final_wiring_reference.png`](hardware/circuit_diagram/final_wiring_reference.png) | 双 ESP32-S3 成品接线参考图 |
| [`documents/early_design/original_presentation.pptx`](documents/early_design/original_presentation.pptx) | 原始课程 PPT；部分内容是早期方案 |
| [`demo/prototype_demo.mp4`](demo/prototype_demo.mp4) | 原始演示视频 |

## 硬件连接

| 盒子板功能 | GPIO |
| --- | --- |
| DS18B20 DQ | 4 |
| BMP280 SDA / SCL | 8 / 9 |
| 红 / 黄 / 绿灯 | 5 / 6 / 7 |
| UART RX / TX | 18 / 17 |

底座板 UART RX/TX 同为 GPIO 18/17。**盒子 TX17 接底座 RX18，底座 TX17 接盒子 RX18，两板 GND 相连**；板间速率 9600 bps。USB 调试串口为 115200 bps。接线图中的传感器上拉、模块选择脚及 LED 电阻请对照实物再核对。霍尔传感器在当前两份固件中没有读取代码，不列为已实现功能。

## 烧录与手机访问

1. Arduino IDE 安装 ESP32 开发板支持，并按实物选择 ESP32-S3 板型。盒子固件另需安装 Adafruit BMP280 Library、Adafruit BusIO、Adafruit Unified Sensor、OneWire 和 DallasTemperature。
2. 分别打开两份 `.ino`，选择对应开发板和实际 COM 端口烧录。仓库底座代码中的热点密码是公开示例值，**烧录前请改为自己的密码**，不要把真实密码提交到 GitHub。
3. 按上图连接两板 UART 和共地，分别用 USB 给两板供电。手机连接 `Xianxu-Box`，浏览器打开 `http://192.168.4.1/`。热点提示“无互联网连接”是正常的。
4. 在“设备”页查看实时温压；在“记录”页保存食材和计划食用日期。演示另一份食材前先结束当前记录。

修改 `page.html` 后，在底座程序目录运行 `powershell -ExecutionPolicy Bypass -File .\build_page.ps1`，生成新的 `Page.h` 再烧录。

## 资料说明

PPT 是原始汇报稿，包含 STC89C51、Keil C51、电池及自动保鲜判断等早期设计文字，**不代表本仓库固件已经实现这些功能**。当前程序以本 README 与两份 `.ino` 为准。PPT 内含个人信息，因此仓库先设为私有。
