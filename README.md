# Smart Monitor

<p align="center">
  <strong>English</strong> | <a href="README.zh-CN.md">简体中文</a>
</p>

<p align="center">
  A local desktop multi-channel surveillance system built with <strong>C++17</strong>, <strong>Qt Widgets</strong>, <strong>OpenCV DNN (YOLO ONNX)</strong>, and <strong>MySQL 8</strong>, structured around a decoupled MVC architecture.
</p>

---

## Key Features

- **Multi-Channel Real-Time Monitoring**
  - Supports 1-channel focus view and 4-channel split-screen monitoring (`MonitorMainWindow`).
  - Supports physical USB cameras as well as local video files for offline simulation and testing.
  - Floating capture trigger for on-demand snapshots during live monitoring and video playback.
- **Native C++ YOLO Human Detection**
  - Runs YOLO ONNX models natively via OpenCV's `dnn` module (`DetectionWorker` / `YoloDemo`) in background threads without Python runtime overhead.
  - Configurable detection sampling intervals and debounced entry/exit state tracking to reduce false alarms.
- **Event-Driven Recording & Traceable Burst Capture**
  - Automatically switches into event recording upon human detection and triggers a 3-shot burst capture linked to both event logs and recordings via **MySQL transactions**.
  - Records millisecond video offsets (`picture_from_video_position`), enabling one-click jump from an event log or snapshot directly to the corresponding timestamp in the video player.
- **Storage Health Monitoring & Audit Logging**
  - `StorageController` periodically checks available disk space on the configured storage path, surfaces low-space alerts across views, and persists alerts into `log_system`.
  - Structured three-tier logging (`log_user`, `log_system`, `log_thing`) with filtering, result counts, and pagination.
- **Role-Based Access Control**
  - Separates **Guest** (live view only) and **Administrator** modes (playback, audit logs, channel & storage configuration).
  - Tracks failed login attempts and temporary account lockouts (`failed_attempts`, `locked_until`).

---

## Architecture

The codebase follows a clean **Model–View–Controller (MVC)** layout with dedicated worker threads for frame acquisition and DNN inference:

```text
smart_monitor/
├── main.cpp                      # Application entry point & externalized DB configuration loader
├── smart_monitor.pro             # Qt qmake project configuration (C++17, configurable OPENCV_ROOT)
├── config.example.ini            # Template for local MySQL credentials (copy to config.ini)
├── model/                        # Data access, hardware capture, and inference workers
│   ├── dbconn.*                  # MySQL connection wrapper with prepared statements & transactions
│   ├── cameraworker.*            # OpenCV threaded video capture loop
│   ├── detectionworker.*         # Background YOLO ONNX human detection worker
│   ├── cameradevicemodel.*       # Camera & channel state persistence
│   ├── recordingmodel.*          # Scheduled & event recording metadata + dual-table transactions
│   ├── videomodel.*              # Playback & snapshot query model
│   ├── logmodel.*                # User, system, and anomaly event log queries
│   └── usermodel.*               # Authentication & lockout state model
├── controller/                   # Business logic & signal orchestration
│   ├── cameracontroller.*        # Frame routing, detection triggering, and overlay dispatch
│   ├── recordingcontroller.*     # Normal/event recording lifecycle & burst capture scheduling
│   ├── storagecontroller.*       # Periodic disk space monitoring & low-space alerting
│   ├── videocontroller.*         # Playback filtering & snapshot-to-video seeking
│   ├── logcontroller.*           # Audit log recording & paginated retrieval
│   └── logincontroller.*         # Login/registration validation & permission switching
├── view/                         # Qt Widgets UI & QSS-styled views
│   ├── mainwindow.*              # Primary navigation shell & status bar
│   ├── monitormainwindow.*       # 1/4-channel live monitoring view
│   ├── normalvideoreviewwindow.* # Scheduled recording playback & playback capture
│   ├── movingdetectvideoreviewwindow.* # Human-detection event video review
│   ├── logreviewwindow.*         # Paginated log review & linked snapshot/video inspection
│   ├── settingwindow.*           # Channel mapping, storage directories, and sampling settings
│   └── loginwindow.*             # Login & registration dialog
├── models/                       # Place local YOLO ONNX weights here (excluded from Git)
├── sql/                          # MySQL schema initialization script & ER diagram
├── styles/ & icons/              # QSS stylesheets & Qt resource bundles
└── yolo_demo_test/               # Standalone OpenCV DNN YOLO inference test harness
```

### Database ER Diagram

![Database ER Diagram](sql/smart_monitor.drawio.png)

---

## Tech Stack

| Layer | Technology |
| :--- | :--- |
| **Language** | C++17 |
| **GUI & Runtime** | Qt (Widgets, Multimedia, MultimediaWidgets, SQL, Core) |
| **Computer Vision** | OpenCV 4.x (`core`, `imgproc`, `imgcodecs`, `videoio`, `highgui`, `dnn`) |
| **AI Model** | YOLO exported to ONNX (`models/yolo26n.onnx`) |
| **Database** | MySQL 8.0+ (with `CHECK` constraints, foreign keys, indexes, and transactions) |

---

## Getting Started

### 1. Prerequisites

- Qt 6 (or Qt 5.15+) with the **QMYSQL** SQL driver built/installed
- OpenCV 4.x
- MySQL 8.0+

### 2. Initialize the Database

Start your local MySQL service and run the schema script from the repository root:

```bash
mysql -u root -p < sql/smart_monitor_database_sql.sql
```

This creates the `smart_monitor` database, tables (`camera`, `channel`, `user`, `video`, `picture`, `log`, `log_user`, `log_system`, `log_thing`), 4 default channels, and a local demo account.

### 3. Configure Database Credentials

Copy the template config file and fill in your local MySQL credentials (`config.ini` is git-ignored):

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

Alternatively, credentials can be supplied via environment variables (which take precedence over `config.ini`):

- `SMART_MONITOR_DB_HOST`
- `SMART_MONITOR_DB_PORT`
- `SMART_MONITOR_DB_USER`
- `SMART_MONITOR_DB_PASSWORD`
- `SMART_MONITOR_DB_NAME`

### 4. Prepare the YOLO ONNX Model

Large model weights are excluded from Git. Place `yolo26n.onnx` under `models/` (see [`models/README.md`](models/README.md) for export instructions).

### 5. Build & Run

- **OpenCV Path**: By default, `smart_monitor.pro` checks `OPENCV_ROOT` from qmake arguments or environment variables, falling back to `/opt/homebrew/opt/opencv@4` on macOS. On Linux/Windows, set `OPENCV_ROOT` accordingly (e.g., `qmake OPENCV_ROOT=/usr/local smart_monitor.pro`).
- **Qt Creator**: Open `smart_monitor.pro`, set **Projects → Run → Working Directory** to the repository root so `config.ini` and `models/yolo26n.onnx` resolve properly, then build and run.

---

## Security Notes

- All database queries use parameterized prepared statements (`QSqlQuery::prepare` + `bindValue`) via `DbConn::execPrepared`.
- Database credentials are loaded externally from `config.ini` or environment variables and are never hardcoded in source control.
- *Future Improvement*: User account storage in `UserModel` currently uses unsalted MD5 to stay compatible with the initial local schema; migrating to salted `SHA-256` or `Argon2` is recommended before any multi-user or networked deployment.
