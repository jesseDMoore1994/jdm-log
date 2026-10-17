#ifndef JDM_LOG_H
#define JDM_LOG_H

#define JDM_LOG_LEVEL_DEBUG 0
#define JDM_LOG_LEVEL_INFO 1
#define JDM_LOG_LEVEL_WARNING 2
#define JDM_LOG_LEVEL_ERROR 3
#define JDM_LOG_LEVEL_NOTICE 4
#define JDM_LOG_LEVEL_UNKNOWN 5

void jdm_log_message(int level, const char *file, int line, const char *fmt,
                     ...);
#define JDM_LOG_DEBUG(fmt, ...)                                                \
  jdm_log_message(JDM_LOG_LEVEL_DEBUG, __FILE__, __LINE__, fmt, ##__VA_ARGS__)
#define JDM_LOG_INFO(fmt, ...)                                                 \
  jdm_log_message(JDM_LOG_LEVEL_INFO, __FILE__, __LINE__, fmt, ##__VA_ARGS__)
#define JDM_LOG_WARNING(fmt, ...)                                              \
  jdm_log_message(JDM_LOG_LEVEL_WARNING, __FILE__, __LINE__, fmt, ##__VA_ARGS__)
#define JDM_LOG_ERROR(fmt, ...)                                                \
  jdm_log_message(JDM_LOG_LEVEL_ERROR, __FILE__, __LINE__, fmt, ##__VA_ARGS__)
#define JDM_LOG_NOTICE(fmt, ...)                                               \
  jdm_log_message(JDM_LOG_LEVEL_NOTICE, __FILE__, __LINE__, fmt, ##__VA_ARGS__)

void jdm_log_set_level(int level);
#define JDM_LOG_SET_DEBUG() jdm_log_set_level(JDM_LOG_LEVEL_DEBUG)
#define JDM_LOG_SET_INFO() jdm_log_set_level(JDM_LOG_LEVEL_INFO)
#define JDM_LOG_SET_WARNING() jdm_log_set_level(JDM_LOG_LEVEL_WARNING)
#define JDM_LOG_SET_ERROR() jdm_log_set_level(JDM_LOG_LEVEL_ERROR)
#define JDM_LOG_SET_NOTICE() jdm_log_set_level(JDM_LOG_LEVEL_NOTICE)

#define JDM_LOG_COLOR_DEBUG "\x1b[36m"       // Cyan
#define JDM_LOG_COLOR_INFO "\x1b[32m"        // Green
#define JDM_LOG_COLOR_WARNING "\x1b[33m"     // Yellow
#define JDM_LOG_COLOR_ERROR "\x1b[31m"       // Red
#define JDM_LOG_COLOR_NOTICE "\x1b[35m"      // Magenta
#define JDM_LOG_COLOR_RESET "\x1b[0m"        // Reset to default color
#define JDM_LOG_COLOR_TIMESTAMP "\x1b[1;37m" // Bold white

#define JDM_LOG_DISABLE_COLOR 0
#define JDM_LOG_ENABLE_COLOR 1
void jdm_log_set_color(int enable);

#define JDM_LOG_OUTPUT_CONSOLE 0
#define JDM_LOG_OUTPUT_FILE 1
void jdm_log_set_output(int output_type, const char *file_path);

#define JDM_LOG_TIMESTAMP_FORMAT "%Y-%m-%d %H:%M:%S"
#define JDM_LOG_DISABLE_TIMESTAMP 0
#define JDM_LOG_ENABLE_TIMESTAMP 1
void jdm_log_enable_timestamps(int enable);
void jdm_log_set_timestamp_format(const char *format);
void jdm_log_reset_timestamp_format(void);

#define JDM_LOG_DISABLE_FILE_LINE_INFO 0
#define JDM_LOG_ENABLE_FILE_LINE_INFO 1
void jdm_log_enable_file_line_info(int enable);

#define JDM_LOG_DISABLE_THREAD_SAFE 0
#define JDM_LOG_ENABLE_THREAD_SAFE 1
void jdm_log_enable_thread_safe(int enable);

#define JDM_LOG_DISABLE_THREAD_ID 0
#define JDM_LOG_ENABLE_THREAD_ID 1
void jdm_log_enable_thread_id(int enable);

void jdm_log_init();
void jdm_log_cleanup();

#endif // JDM_LOG_H
