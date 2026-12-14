# 智能监控系统（Smart Monitor）

<p align="center">
  <a href="README.md">English</a> | <strong>简体中文</strong>
</p>

<p align="center">
  基于 <strong>C++17</strong>、<strong>Qt Widgets</strong>、<strong>OpenCV DNN（YOLO ONNX）</strong> 与 <strong>MySQL 8</strong> 开发的本地桌面多路智能监控系统，采用清晰解耦的 MVC 架构。
</p>

---

## 核心功能

- **多路实时监控**
  - 支持 1 路单画面放大与 4 路分屏同屏监控（`MonitorMainWindow`）。
  - 支持接入本地 USB 摄像头，也支持在无多路硬件摄像头时用本地视频文件进行模拟测试。
  - 提供悬浮抓拍按钮，支持实时监控与录像回放中的随时手动抓拍。
- **C++ 原生 YOLO 人体侦测**
  - 基于 OpenCV `dnn` 模块在后台线程原生加载并推理 YOLO ONNX 模型（`DetectionWorker` / `YoloDemo`），无需 Python 运行时。
  - 支持可配置的检测采样间隔，并结合人体进入/连续无框离开状态判定，降低误报率。
- **事件联动录像与三连拍事务溯源**
  - 检测到人体进入后自动切换为事件录像，触发异常事件 3 连拍，并通过 **MySQL 事务**完成异常日志、抓拍图片与录像记录的原子化关联入库。
  - 记录抓拍对应的录像毫秒偏移量（`picture_from_video_position`），支持从异常日志或抓拍图一键跳转定位至录像对应秒数。
- **磁盘容量监测与分级日志审计**
  - `StorageController` 定时巡检配置目录所在磁盘的剩余空间，低空间时在全页面底栏告警并写入系统日志。
  - 实现三级结构化日志（用户操作日志 `log_user`、系统日志 `log_system`、异常侦测日志 `log_thing`），支持筛选、计数与分页查询。
- **角色权限与账号安全**
  - 区分 **游客模式**（仅查看实时画面）与 **管理员模式**（录像回放、日志审计、通道与存储路径配置）。
  - 支持登录失败计数与临时锁定机制（`failed_attempts`、`locked_until`）。

---

## 系统架构

项目严格按 **Model–View–Controller（MVC）** 分层组织，并将视频采帧与 AI 推理隔离至独立工作线程：

```text
smart_monitor/
├── main.cpp                      # 程序入口与外部化数据库配置加载
├── smart_monitor.pro             # Qt qmake 工程配置（C++17，支持 OPENCV_ROOT 覆盖）
├── config.example.ini            # 本地 MySQL 配置模板（复制为 config.ini 后填写）
├── model/                        # 数据访问、硬件采集与推理工作线程
│   ├── dbconn.*                  # MySQL 连接封装（预处理语句 + 事务控制）
│   ├── cameraworker.*            # OpenCV 独立线程摄像头采帧
│   ├── detectionworker.*         # 后台 YOLO ONNX 人体检测工作线程
│   ├── cameradevicemodel.*       # 摄像头与通道配置持久化
│   ├── recordingmodel.*          # 常规/事件录像与三连拍双表事务入库
│   ├── videomodel.*              # 录像与抓拍记录查询模型
│   ├── logmodel.*                # 用户/系统/异常日志查询模型
│   └── usermodel.*               # 账号鉴权与登录锁定模型
├── controller/                   # 业务逻辑与信号调度
│   ├── cameracontroller.*        # 图像帧分发、人体检测调度与界面叠加
│   ├── recordingcontroller.*     # 录像状态机切换与异常三连拍调度
│   ├── storagecontroller.*       # 磁盘空间定时巡检与低空间告警
│   ├── videocontroller.*         # 录像筛选、回放抓拍与按秒跳转
│   ├── logcontroller.*           # 审计日志入库与分页检索
│   └── logincontroller.*         # 登录/注册校验与权限切换
├── view/                         # Qt Widgets 界面与 QSS 样式
│   ├── mainwindow.*              # 主框架导航与全局状态栏
│   ├── monitormainwindow.*       # 1/4 画面实时监控大屏
│   ├── normalvideoreviewwindow.* # 常规录像回放与回放抓拍
│   ├── movingdetectvideoreviewwindow.* # 移动侦测事件录像回放
│   ├── logreviewwindow.*         # 分页日志审计与关联图/录像查看
│   ├── settingwindow.*           # 通道绑定、保存目录与检测采样间隔设置
│   └── loginwindow.*             # 登录与注册界面
├── models/                       # 本地 YOLO ONNX 模型存放目录（不纳入 Git）
├── sql/                          # MySQL 建表脚本与数据库 ER 图
├── styles/ & icons/              # QSS 样式表与图标资源包
└── yolo_demo_test/               # OpenCV DNN YOLO 推理独立测试模块
```

### 数据库 ER 图

![数据库 ER 图](sql/smart_monitor.drawio.png)

---

## 技术栈

| 模块 | 技术选型 |
| :--- | :--- |
| **编程语言** | C++17 |
| **界面与框架** | Qt（Widgets、Multimedia、MultimediaWidgets、SQL、Core） |
| **计算机视觉** | OpenCV 4.x（`core`, `imgproc`, `imgcodecs`, `videoio`, `highgui`, `dnn`） |
| **检测模型** | YOLO ONNX 模型（`models/yolo26n.onnx`） |
| **数据库** | MySQL 8.0+（`CHECK` 约束、外键关联、联合索引、事务支持） |

---

## 快速开始

### 1. 环境依赖

- Qt 6（或 Qt 5.15+），并已安装/编译 **QMYSQL** 数据库驱动
- OpenCV 4.x
- MySQL 8.0+

### 2. 初始化数据库

启动本地 MySQL 服务，在项目根目录执行建表脚本：

```bash
mysql -u root -p < sql/smart_monitor_database_sql.sql
```

脚本会自动创建 `smart_monitor` 数据库及相关表（`camera`、`channel`、`user`、`video`、`picture`、`log`、`log_user`、`log_system`、`log_thing`），并初始化 4 个默认通道与本地演示账号。

### 3. 配置数据库连接

复制配置模板并填写你的本地 MySQL 密码（`config.ini` 已加入 `.gitignore`，不会提交到 Git）：

```bash
cp config.example.ini config.ini
```

```ini
[mysql]
host=localhost
port=3306
user=root
password=your_mysql_password_here
database=smart_monitor
```

也支持通过环境变量覆盖（优先级高于 `config.ini`）：

- `SMART_MONITOR_DB_HOST`
- `SMART_MONITOR_DB_PORT`
- `SMART_MONITOR_DB_USER`
- `SMART_MONITOR_DB_PASSWORD`
- `SMART_MONITOR_DB_NAME`

### 4. 准备 YOLO ONNX 权重

大体积模型权重已移出 Git 仓库以保持克隆轻量。请将 `yolo26n.onnx` 放置于 `models/` 目录下（导出与放置方式见 [`models/README.md`](models/README.md)）。

### 5. 编译与运行

- **OpenCV 路径**：`smart_monitor.pro` 优先读取 qmake 参数或环境变量中的 `OPENCV_ROOT`，未设置时默认回退到 macOS Homebrew 路径 `/opt/homebrew/opt/opencv@4`。Linux / Windows 用户可通过 `qmake OPENCV_ROOT=/your/opencv/path smart_monitor.pro` 指定。
- **Qt Creator**：打开 `smart_monitor.pro`，在 **项目 → 运行设置** 中将 **工作目录（Working Directory）** 设置为仓库根目录（确保正常读取 `config.ini` 与 `models/yolo26n.onnx`），点击编译运行即可。

---

## 安全说明

- 所有 SQL 读写均通过 `DbConn::execPrepared` 使用参数化预处理语句（`QSqlQuery::prepare` + `bindValue`），防止 SQL 注入。
- 数据库密码全部外置到 `config.ini` 或环境变量，源码与 Git 历史中不含真实凭据。
- *后续优化方向*：`UserModel` 当前为兼容初始本地库结构采用无盐 MD5 校验用户密码，如需面向多用户或联网场景部署，建议升级为加盐 `SHA-256` 或 `Argon2`。
