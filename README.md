# 五板多参数监护仪（工程样机）

基于五块 STM32F407 开发板的多参数生理监护系统：本地采集与显示，CANopen 板间组网，网关经 MQTT/TLS 上云，网页实时监护，并在网关喇叭上做语音播报。

**状态：2026-11-30 收尾冻结。** 本阶段验收已于 2026-11-27 通过（附负责人已接受的限制），之后完成的屏幕与云端改进均已上线并复核通过。工程样机，**非临床用途**。

## 从这里开始

| 文档 | 用途 |
|---|---|
| [项目书（PDF）](docs/project-book/五板多参数监护仪项目书.pdf) · [Markdown](docs/project-book/五板多参数监护仪项目书.md) | 对外介绍：需求、硬件、软件、问题与解决、操作规程、物料与验收汇总 |
| [维护手册](docs/handbook/README.md) | 13 篇，按任务查：接线、各节点、心电算法、CANopen、网关、云端、构建烧录、测试验收、问题档案 |
| [验收报告](docs/acceptance/ACCEPTANCE-REPORT.md) | 合同逐条结论、已接受的限制、冻结镜像身份 |

## 系统组成

| 节点 | CANopen 节点号 | 职责 | 主要外设 |
|---|---|---|---|
| 血氧节点（A） | 1 | SpO₂、脉率、PPG | AFE4490 血氧模块（UART 57600）、本地屏 |
| 心电呼吸节点（B） | 2 | ECG/HR、阻抗呼吸 RESP/RR | ADS1292R（SPI，250 SPS）、本地屏 |
| 网关（C） | 3 | 双段 CAN 汇聚、授时、MQTT 上云、断网保留、语音播报 | ESP-01S（TLS 透传）、TW-TTS + 喇叭 |
| 体温节点（D） | 4 | 物体表面温度 | GY-614 红外测温（UART 9600，只收）、本地屏 |
| 血压节点（E） | 5 | 无创血压 | HKB-08B+ 血压模块（UART 115200）、本地屏 |

括号里的字母是仓库目录和内部文档使用的代号（`node-a/` … `node-e/`，网关代码在 `gateway/`）。

```mermaid
flowchart TB
  subgraph seg1["CAN 段一"]
    A["血氧节点 A"]
    E["血压节点 E"]
  end
  subgraph seg2["CAN 段二"]
    B["心电呼吸节点 B"]
    D["体温节点 D"]
  end
  seg1 --> GT["GCAN GT-246-4 网桥<br/>拆为四个约 60 Ω 子段"]
  seg2 --> GT
  GT --> C["网关 C<br/>双 CAN 汇聚 · SNTP 授时"]
  C -->|"ESP-01S · MQTT 3.1.1 / TLS"| Broker["Mosquitto Broker"]
  Broker --> BE["后端 FastAPI<br/>校验 · 快照 · 播报规则"]
  BE -->|"WSS 快照 100 ms"| Web["网页监护<br/>波形 · 数值 · 立即播报"]
  BE -->|"MPB1 语音帧"| Broker
  Broker --> C
  C --> TTS["TW-TTS + 喇叭"]
```

**技术栈：**
- **固件：** C、裸机协作循环、CANopenNode v4.0、coreMQTT（MQTT 3.1.1）。网关用 8 MHz HSE、无 PLL；采集节点 168 MHz。
- **云端：** Mosquitto、Python / FastAPI、Nginx / systemd。
- **网页：** TypeScript、Vite、Canvas 2D。
- **时间：** 网关 SNTP 授时，用 CANopen TIME 下发 UTC；四块本地屏和网页统一显示北京时间。

## 冻结版本（2026-11-30）

| 组成 | 版本 |
|---|---|
| 血氧节点 | 应用 `20c707c0…`（34,688 B） |
| 心电呼吸节点 | K6 `624f6a86…`（44,776 B） |
| 网关 | WP-AZ（code `9d190246…`），未变 |
| 体温节点 | 应用 `71bc94a1…`（25,144 B） |
| 血压节点 | 应用 `c921b50a…`（29,808 B） |
| 云端后端 | release `r132-3b72132` |
| 网页 | `web-20261130-02` |

完整哈希、写后整片 SHA 和回退点见验收报告 §5。代码冻结标签：`closeout/20261201`。

## 开发与验证

主机测试不操作硬件、不访问正式端点。主机测试通过不等于 ARM 镜像或实板通过。

```bash
# 云端后端（项目 venv）
python -m pip install -r cloud/backend/requirements-dev.txt -c cloud/backend/requirements.lock
MONITOR_TESTING=1 python -m pytest cloud/backend/tests -q
MONITOR_TESTING=1 MPM_NODE_PROFILE=five python -m pytest cloud/backend/tests/test_five_node.py cloud/backend/tests/test_broadcast.py -q

# 网页
cd cloud/web && npm ci --no-audit --no-fund && npm test && npm run build
```

- **固件构建：** 位级复现用 Arm GNU 14.2.1；A、B、D、E 的正式镜像用 Keil ARMCC 5.06（Windows）。各板的构建和烧录流程见手册 07。
- **烧录：** Flash 烧录、配置区写入、回滚，每一项都需要负责人单独放行。
- **不进入仓库的内容：** 凭据、私有网络配置、硬件 UID、真人原始记录。

## 目录

| 目录 | 内容 |
|---|---|
| `node-a/`、`node-b/`、`node-d/`、`node-e/` | 采集节点源码、主机测试与板级工具 |
| `gateway/` | 网关：双 CAN、CANopen、MQTT、透传、断网保留、语音下行 |
| `cloud/` | Broker 配置、后端、网页、WebAI |
| `docs/project-book/` | 项目书（最终版 PDF/Markdown 及 PDF 构建脚本） |
| `docs/handbook/` | 维护手册 |
| `docs/acceptance/` | 验收报告 |
| `docs/issues/` | 未关闭问题（体温节点 TPDO 缺帧） |
| `ecg-source/` | 心电信号源（第二块 F407 输出标准心电波形，用于 B 板联调） |
| `tools/` | 五板构建入口 `build_five_node.py` 与主机联测脚本 |

## 关于本资料包

本资料包是交接版，由 GitHub `main`（`c9783e8`，标签 `closeout/20261209`）导出后裁剪而成，**不含 git 历史**。

- **已剔除**：
  - 模块厂家资料：ADS1292R、AFE4490、GY-614、HKB-08B+、串口屏开发包、GCAN 网桥手册、开发板原理图；
  - 开发过程签订的合同和早期方案；
  - 开发过程记录：任务卡、执行回执、复核记录、证据日志、历史代码快照。
- **保留**：全部源码、主机测试、构建脚本、第三方开源库（CANopenNode、coreMQTT 等，构建需要），以及项目书、维护手册、验收报告。
- B 板构建要校验的两份清单单独保留在 `node-b/evidence/`。
- 手册和验收报告里引用的回执编号（如 R125）和 `node-b/docs/…`、`…/evidence/…` 路径，指向的是已剔除的过程记录，文中结论不受影响。
- `node-b/tests/` 中少数用例针对历史开发轮次，要读已剔除的过程文件，在本资料包里会失败。云端、网关的 CI 检查不受影响。
