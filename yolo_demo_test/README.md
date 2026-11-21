# YOLO 人体检测 Demo

## 视频验证

使用 `models/yolo26n.onnx`。在 Qt Creator 中把工作目录设为工程根目录，启用 `main.cpp` 里的 `yoloToDetectPersonVideo()` 调用，分别传入两段视频的路径。运行到视频结束，记录读取帧数和检出人体的帧数。

| 测试视频 | 检查内容 |
| --- | --- |
| 有人视频 `video/test-video.mp4` | 能读到视频帧。抽查人物移动和靠近画面边缘时，绿框是否贴合原画面中的人物。 |
| 无人视频 `Running_Stream_Of_Water.webm` | 能读到视频帧。溪流和水面一直在动，检出人体的帧数应为 0。 |

无人素材由 jLasWilson 发布，采用 CC0 1.0。下载后将本地文件路径传给视频检测函数。 [素材页](https://commons.wikimedia.org/wiki/File:Running_Stream_Of_Water.webm) · [下载 WebM 原片](https://upload.wikimedia.org/wikipedia/commons/e/ef/Running_Stream_Of_Water.webm) · [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/)

本机通过临时测试入口调用了现有的 `yoloToDetectPersonVideo()`。有人样例读到 356 帧，356 帧检出人体。无人原片读到 572 帧，其中第 521 帧误报 1 个人体框，置信度约为 `0.285`，其余 571 帧未检出人体。复查误报帧，画面里只有水和石子。
## 检测事件与录像接口约定

下面是接入实时监控时的数据约定。当前 Demo 提供视频逐帧检测和画框，事件通知、截图入库和录像切换待后续实现。

| 数据从哪里到哪里 | 传递内容 |
| --- | --- |
| 采集模块 → 检测模块 | 原始 `cv::Mat` 帧、`channelId`、`cameraId`、`capturedAt`。通道和设备 ID 在采集时随帧一起记录，之后换绑也能保留事件发生时的来源。 |
| 检测模块 → 预览和事件判断 | 同一帧的来源信息，以及 `detectPersonBoxes()` 返回的 `std::vector<cv::Rect>`。框使用原画面坐标。空列表表示这一帧未检出人体。 |
| 事件处理 → 录制模块 | `eventId`、`channelId`、`cameraId`、`triggeredAt`。触发时间取该帧的采集时间。原始触发帧交给截图流程，作为第一张异常图。 |

例如，2 号通道连续 30 帧都检出人，预览可以逐帧更新绿框，录制模块只接收一次开始请求。单画面模式下，只有启用了侦测的真实摄像头通道能触发事件。事件录像期间抑制重复触发，录像结束且人离开侦测区域后，该通道才能再次触发。本地视频 Demo 只验证检测效果。

1. **触发时**，在同一个事务中写入 `log` 和 `log_thing`，使用 `log_type = 2`，以生成的 `log_id` 作为 `eventId`。先让截图通过 `picture.event_id` 关联到该事件。
2. **录制时**，按通道结束当前普通录像，开启约一分钟的事件录像。事件截图保存触发帧和随后的两帧，截图使用原始画面。
3. **文件成功关闭后**，登记事件录像，在同一个事务中补齐 `log_thing.video_id` 和对应截图的 `picture.video_id`。`picture_from_video_position` 记录对应帧在录像内的毫秒偏移。若录像以触发帧开头，第一张图的偏移就是 `0`。找不到对应帧时，播放偏移保持为空。
4. **录制失败时**，保留事件和已保存的截图，`video_id` 保持为空。记录失败原因，并在设备可用时恢复普通录像。

[YOLO 检测函数](yolodemo.h) · [MySQL 表结构](../sql/smart_monitor_database_sql.sql)
