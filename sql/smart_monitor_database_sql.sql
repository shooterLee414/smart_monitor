CREATE DATABASE IF NOT EXISTS smart_monitor
    DEFAULT CHARACTER SET utf8mb4;

USE smart_monitor;

CREATE TABLE IF NOT EXISTS camera (
    camera_id INTEGER AUTO_INCREMENT PRIMARY KEY,
    camera_name VARCHAR(100) NOT NULL,
    camera_status BOOLEAN NOT NULL,
    camera_online BOOLEAN NOT NULL,
		
		CHECK (camera_status IN (0, 1)),
		CHECK (camera_online IN (0, 1))
);

CREATE TABLE IF NOT EXISTS channel (
		channel_id INTEGER AUTO_INCREMENT PRIMARY KEY,
		channel_name VARCHAR(100) NOT NULL,
		/* 可以为空，同一摄像头不能重复绑定 */
		camera_id INTEGER UNIQUE,
		FOREIGN KEY (camera_id) REFERENCES
		camera(camera_id),
		/* 0：无来源，1：摄像头，2：本地文件 */
		/* 0: camera_id = NULL, source_file_path = NULL */
		/* 1: camera_id = NOT NULL, source_file_path = NULL */
		/* 2: camera_id = NULL, source_file_path = NOT NULL AND MUST CAN BE USED */
		source_type INTEGER NOT NULL,
		source_file_path VARCHAR(1024),
		
		CHECK(
				(
				source_type = 0
				AND camera_id IS NULL
				AND source_file_path IS NULL
				)
				OR
				(
				source_type = 1
				AND camera_id IS NOT NULL
				AND source_file_path IS NULL
				)
				OR
				(
				source_type = 2
				AND CHAR_LENGTH(TRIM(source_file_path)) > 0
				AND camera_id IS NULL
				AND source_file_path IS NOT NULL				
				)
		)
);

CREATE TABLE IF NOT EXISTS user (
		user_id INTEGER AUTO_INCREMENT PRIMARY KEY,
		user_name VARCHAR(100) NOT NULL UNIQUE,
		user_password VARCHAR(100) NOT NULL,
		user_status BOOLEAN NOT NULL,
		user_online BOOLEAN NOT NULL,
		
		CHECK (user_status IN (0, 1)),
		CHECK (user_online IN (0, 1))
);

CREATE TABLE IF NOT EXISTS log (
		log_id INTEGER AUTO_INCREMENT PRIMARY KEY,
		/* 0:用户操作；1: 系统日志；2: 异常时间自动检测 */
		log_type INTEGER NOT NULL,
		log_time DATETIME NOT NULL,
		
		CHECK (log_type IN (0, 1, 2))
);

CREATE TABLE IF NOT EXISTS video(
		video_id INTEGER AUTO_INCREMENT PRIMARY KEY,
		camera_id INTEGER,
		FOREIGN KEY (camera_id) REFERENCES 
		camera(camera_id),
		channel_id INTEGER NOT NULL,
		FOREIGN KEY (channel_id) REFERENCES
		channel(channel_id),
		/* 0：普通录像，1：移动侦测录像 */
		video_type BOOLEAN NOT NULL,
		/* 0: 正在录制；1: 录制完成；2: 录制失败 */
		video_status INTEGER NOT NULL,
		video_name VARCHAR(100) NOT NULL,
		video_save_path VARCHAR(1024) NOT NULL,
		video_start_time DATETIME NOT NULL,
		/* 录像未结束或异常中断时，结束时间和大小可以为空 */
		video_end_time DATETIME,
		video_size BIGINT UNSIGNED,
		/* 为字段添加约束 */
		CHECK (
				video_status IN (0, 1, 2)
				AND video_type IN (0, 1)
				),
    CHECK (
        video_end_time IS NULL
        OR video_end_time >= video_start_time
    ),
		CHECK(
				video_status <> 1
				OR (
						video_end_time IS NOT NULL
						AND video_size IS NOT NULL
						AND video_size > 0
				)
		)
);

CREATE TABLE IF NOT EXISTS log_user (
		user_id INTEGER NOT NULL,
		FOREIGN KEY (user_id) REFERENCES
		user(user_id),
		log_id INTEGER PRIMARY KEY,
		FOREIGN KEY (log_id) REFERENCES
		log(log_id),
		log_text TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS log_system (
		log_id INTEGER PRIMARY KEY,
		FOREIGN KEY (log_id) REFERENCES
		log(log_id),
		log_text TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS log_thing (
		/* Foreign Key 1 */
		video_id INTEGER,
		FOREIGN KEY (video_id) REFERENCES
		video(video_id),
		/* Foreign Key 2 */
		camera_id INTEGER,
		FOREIGN KEY (camera_id) REFERENCES
		camera(camera_id),
		/* Foreign Key 3 */
		channel_id INTEGER NOT NULL,
		FOREIGN KEY (channel_id) REFERENCES
		channel(channel_id),
		/* Foreign Key 4 */
		log_id INTEGER PRIMARY KEY,
		FOREIGN KEY (log_id) REFERENCES
		log(log_id),
		log_text TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS picture(
		picture_id INTEGER AUTO_INCREMENT PRIMARY KEY,
		/* Foreign Key 1 */
		event_id INTEGER,
		FOREIGN KEY (event_id) REFERENCES 
		log_thing(log_id),
		/* Foreign Key 2 */
		video_id INTEGER,
		FOREIGN KEY (video_id) REFERENCES
		video(video_id),
		/* Foreign Key 3 */
		camera_id INTEGER,
		FOREIGN KEY (camera_id) REFERENCES
		camera(camera_id),
		/* Foreign Key 4 */
		channel_id INTEGER NOT NULL,
		FOREIGN KEY (channel_id) REFERENCES
		channel(channel_id),
		/*  */
		picture_type BOOLEAN NOT NULL,
		picture_name VARCHAR(100) NOT NULL,
		/* 单位：毫秒 */
		picture_from_video_position BIGINT UNSIGNED,
		picture_save_path VARCHAR(1024) NOT NULL,
		picture_save_time DATETIME NOT NULL,
		picture_capture_time DATETIME NOT NULL,
		picture_size BIGINT UNSIGNED NOT NULL,
		
		CHECK(picture_type IN (0, 1))
);

CREATE INDEX idx_video_channel_start
ON video (channel_id, video_start_time);

CREATE INDEX idx_picture_channel_capture
ON picture (channel_id, picture_capture_time);

CREATE INDEX idx_log_time
ON log (log_time);



SELECT User, Host FROM mysql.user WHERE User = 'user';

INSERT INTO smart_monitor.`user`
    (user_name, user_password, user_status, user_online)
VALUES
    ('lee', 'cc03e747a6afbbcbf8be7668acfebee5', 1, 0);
		
ALTER TABLE `smart_monitor`.`user`
ADD COLUMN `locked_until` DATETIME NULL DEFAULT NULL;