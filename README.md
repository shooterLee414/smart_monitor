# 智能监控系统 (Smart Monitor)

这是一个基于 **C++、Qt、OpenCV 和 MySQL** 开发的本地桌面智能监控项目（个人课程大作业）。

系统支持连接本地摄像头进行多画面实时监控，并在检测到有人出现时自动利用 **YOLO 模型**进行人体识别与画框标记，同时具备录像回放、事件截图查看和操作日志审计等功能。

---

## 📌 主要功能

1. **实时监控画面**
   - 支持 1~4 路画面切换（单画面放大查看 / 四画面同屏监控）。
   - 没有多余摄像头时，支持用本地测试视频模拟画面。
   - 带有悬浮截屏按钮，可以随时手动抓拍当前画面。

2. **AI 人体检测（移动侦测）**
   - 结合 OpenCV 的 DNN 模块和 YOLO ONNX 权重文件，对画面中的人体进行实时识别并绘制绿色标记框。
   - 经过测试，能够有效识别移动的人体，并尽量避免水流、光影等背景噪点的误报。

3. **录像与回放**
   - **常规录像回放**：可以按日期、时间段和通道筛选查看历史录像。
   - **事件录像回放**：专门查看检测到人时触发的录像片段。

4. **事件日志与截图溯源**
   - 每次侦测到人，系统会记录一条事件日志，并自动保存触发瞬间的关键截图。
   - 点击截图可以直接定位到该画面在录像中对应的秒数，方便快速回看。

5. **用户登录与权限**
   - **游客模式**：仅能浏览实时监控画面。
   - **管理员模式**：登录后可查看录像回放、查阅事件日志以及配置摄像头和存储路径。

---

## 💻 开发环境与依赖

- **开发语言**：C++ 17
- **开发工具**：Qt Creator
- **界面框架**：Qt (Widgets, Multimedia, SQL 模块)
- **视觉库**：OpenCV 4.x (主要用到 core, videoio, imgproc, highgui, dnn)
- **数据库**：MySQL 8.0+
- **检测模型**：YOLO ONNX 格式（保存在 `models/` 目录中）

---

## 🚀 运行与配置指南

### 1. 导入数据库
电脑上需要先启动 MySQL 服务，在终端进入项目根目录，运行建表脚本：
```bash
mysql -u root -p < sql/smart_monitor_database_sql.sql
```
> 建表脚本会创建 `smart_monitor` 数据库及相关表（摄像头、通道、视频、图片、日志等）。

### 2. 修改数据库密码
打开 `main.cpp`，把里面的数据库密码改成你本地 MySQL 的密码：
```cpp
const QString user = "root";
const QString password = "你的MySQL密码";
```

### 3. 配置 OpenCV 路径
打开工程配置文件 `smart_monitor.pro`，确认其中的 OpenCV 路径与你电脑上的安装路径一致（默认配置为 macOS Homebrew 路径）：
```qmake
OPENCV_ROOT = /opt/homebrew/opt/opencv@4
```
*(如果是 Windows 或 Linux，修改为对应的 OpenCV 安装路径即可)*

### 4. 编译与运行
- 在 **Qt Creator** 中直接打开 `smart_monitor.pro`。
- **重要**：在“项目” -> “运行设置”中，将**工作目录（Working Directory）**设置为本工程的根目录（否则可能找不到 `models/` 里的 AI 模型和样式表）。
- 点击左下角“运行”按钮即可启动。

---

## 📂 代码结构说明

整个项目按照经典的 **MVC 模式** 进行划分，便于模块解耦和后续答辩讲解：

```text
├── model/                  # 【数据与硬件交互】
│   ├── cameraworker.*      # 封装 OpenCV 摄像头底层采集（独立循环采帧）
│   ├── usermodel.*         # 用户权限与数据模型
│   └── dbconn.*            # 负责 MySQL 数据库连接与读写
│
├── controller/             # 【业务控制】
│   ├── cameracontroller.*  # 负责接收图像帧，调用 YOLO 模型进行画框识别并传给界面
│   └── logincontroller.*   # 负责用户登录逻辑控制
│
├── view/                   # 【界面展示】
│   ├── mainwindow.*        # 软件主框架（左侧导航栏 + 页面切换）
│   ├── monitormainwindow.* # 监控大屏（单/四画面、截屏）
│   ├── normalvideoreviewwindow.*       # 普通录像回放界面
│   ├── movingdetectvideoreviewwindow.* # 侦测事件录像界面
│   ├── logreviewwindow.*   # 日志与抓拍照片查看界面
│   ├── settingwindow.*     # 系统设置界面
│   └── loginwindow.*       # 登录界面
│
├── yolo_demo_test/         # 独立测试 YOLO 人体检测效果的 Demo 代码
├── models/                 # YOLO 的 ONNX 模型文件
├── sql/                    # 数据库建表脚本与 ER 图
└── styles/ / icons/        # 界面美化 QSS 样式表与图标素材
```

---

## 📝 总结与收获

通过本项目，主要完成了以下内容的实践：
1. 掌握了 Qt Widgets 复杂多窗口、多页面栈（QStackedWidget）的 UI 开发与 QSS 界面美化。
2. 熟练运用 OpenCV 进行摄像头视频流采集与图像格式转换（`cv::Mat` 转 `QImage`）。
3. 学习了如何在 C++ 中使用 OpenCV DNN 模块加载 ONNX 深度学习模型，完成实时的目标检测。
4. 实践了规范的数据库关系设计与 MVC 架构，加深了对多模块协同开发的理解。
