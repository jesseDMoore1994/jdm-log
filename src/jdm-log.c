#include "jdm-log.h"
#include <pthread.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static int current_log_level = JDM_LOG_LEVEL_DEBUG;
static int enable_color = JDM_LOG_ENABLE_COLOR;
static int enable_timestamp = JDM_LOG_ENABLE_TIMESTAMP;
static int enable_file_line_info = JDM_LOG_ENABLE_FILE_LINE_INFO;
static int multi_threaded_logging = JDM_LOG_ENABLE_THREAD_SAFE;
static int log_output = JDM_LOG_OUTPUT_CONSOLE;
static int log_thread_id = JDM_LOG_ENABLE_THREAD_ID;
static FILE *log_file = NULL;
static char timestamp_format[64] = JDM_LOG_TIMESTAMP_FORMAT;
static pthread_mutex_t log_mutex = PTHREAD_MUTEX_INITIALIZER;

void jdm_log_message(int level, const char *file, int line, const char *fmt,
                     ...) {
  // if log message is less severe than set log level just exit
  if (level < current_log_level) {
    return;
  }

  // Determine the log level and corresponding color (if color is enabled)
  const char *level_str;
  switch (level) {
  case JDM_LOG_LEVEL_DEBUG:
    level_str = "DBG";
    break;
  case JDM_LOG_LEVEL_INFO:
    level_str = "INF";
    break;
  case JDM_LOG_LEVEL_WARNING:
    level_str = "WRN";
    break;
  case JDM_LOG_LEVEL_ERROR:
    level_str = "ERR";
    break;
  case JDM_LOG_LEVEL_NOTICE:
    level_str = "NTC";
    break;
  default:
    level_str = "UNK";
    break;
  }

  const char *color_code = JDM_LOG_COLOR_RESET;
  if (enable_color) {
    switch (level) {
    case JDM_LOG_LEVEL_DEBUG:
      color_code = JDM_LOG_COLOR_DEBUG;
      break;
    case JDM_LOG_LEVEL_INFO:
      color_code = JDM_LOG_COLOR_INFO;
      break;
    case JDM_LOG_LEVEL_WARNING:
      color_code = JDM_LOG_COLOR_WARNING;
      break;
    case JDM_LOG_LEVEL_ERROR:
      color_code = JDM_LOG_COLOR_ERROR;
      break;
    case JDM_LOG_LEVEL_NOTICE:
      color_code = JDM_LOG_COLOR_NOTICE;
      break;
    default:
      break;
    }
  }

  // Get timestamp if enabled
  char timestamp[64] = "";
  if (enable_timestamp) {
    time_t now = time(NULL);
    struct tm tm_info;
    if (localtime_r(&now, &tm_info) != NULL) {
      strftime(timestamp, sizeof(timestamp), timestamp_format, &tm_info);
    }
  }

  // Format the log message
  char log_buffer[1024];
  va_list args;
  va_start(args, fmt);
  vsnprintf(log_buffer, sizeof(log_buffer), fmt, args);
  va_end(args);

  // If multi-threaded logging is enabled, ensure that the log message is
  // written in a thread-safe manner
  if (multi_threaded_logging) {
    pthread_mutex_lock(&log_mutex);
  }
  char *timestamp_color =
      enable_color ? JDM_LOG_COLOR_TIMESTAMP : JDM_LOG_COLOR_RESET;

  // Output the log message to the appropriate destination
  // The color is applied to the log level string,
  // The timestamp is prepended if enabled.
  // The file and liome omfp number are included if enabled.
  // Example output:
  // 2024-06-01 12:00:00 [Thread x] [DBG] (file.c:line_no): This is a debug
  // message.
  if (log_output == JDM_LOG_OUTPUT_CONSOLE) {
    if (enable_timestamp) {
      fprintf(stdout, "%s%s%s ", timestamp_color, timestamp,
              JDM_LOG_COLOR_RESET);
    }
    if (log_thread_id) {
      fprintf(stdout, "[Thread %lu] ", pthread_self());
    }
    fprintf(stdout, "%s[%s]%s", color_code, level_str, JDM_LOG_COLOR_RESET);
    if (enable_file_line_info) {
      fprintf(stdout, " (%s:%d)", file, line);
    }
    fprintf(stdout, ": %s\n", log_buffer);
    fflush(stdout);
  } else if (log_output == JDM_LOG_OUTPUT_FILE && log_file) {
    if (enable_timestamp) {
      fprintf(log_file, "%s ", timestamp);
    }
    if (log_thread_id) {
      fprintf(log_file, "[Thread %lu] ", pthread_self());
    }
    fprintf(log_file, "[%s]", level_str);
    if (enable_file_line_info) {
      fprintf(log_file, " (%s:%d)", file, line);
    }
    fprintf(log_file, ": %s\n", log_buffer);
    fflush(log_file);
  }

  // Clean up any resources used for formatting the log message
  if (multi_threaded_logging) {
    pthread_mutex_unlock(&log_mutex);
  }
}

void jdm_log_set_level(int level) {
  if (multi_threaded_logging) {
    pthread_mutex_lock(&log_mutex);
  }
  current_log_level = level;
  if (multi_threaded_logging) {
    pthread_mutex_unlock(&log_mutex);
  }
}

void jdm_log_set_color(int enable) {
  if (multi_threaded_logging) {
    pthread_mutex_lock(&log_mutex);
  }
  enable_color = enable;
  if (multi_threaded_logging) {
    pthread_mutex_unlock(&log_mutex);
  }
}

void jdm_log_set_output(int output_type, const char *file_path) {
  if (multi_threaded_logging) {
    pthread_mutex_lock(&log_mutex);
  }
  log_output = output_type;
  if (log_output == JDM_LOG_OUTPUT_FILE) {
    // disable color output when logging to file
    enable_color = JDM_LOG_DISABLE_COLOR;
    if (log_file) {
      fclose(log_file);
    }
    log_file = fopen(file_path, "a");
    if (!log_file) {
      fprintf(stderr, "Failed to open log file: %s\n", file_path);
    }
  } else if (log_output == JDM_LOG_OUTPUT_CONSOLE) {
    // Re-enable color output when logging to console
    enable_color = JDM_LOG_ENABLE_COLOR;
    if (log_file) {
      fclose(log_file);
      log_file = NULL;
    }
  }
  if (multi_threaded_logging) {
    pthread_mutex_unlock(&log_mutex);
  }
}

void jdm_log_enable_timestamps(int enable) {
  if (multi_threaded_logging) {
    pthread_mutex_lock(&log_mutex);
  }
  enable_timestamp = enable;
  if (multi_threaded_logging) {
    pthread_mutex_unlock(&log_mutex);
  }
}

void jdm_log_set_timestamp_format(const char *format) {
  if (multi_threaded_logging) {
    pthread_mutex_lock(&log_mutex);
  }
  strncpy(timestamp_format, format, sizeof(timestamp_format) - 1);
  timestamp_format[sizeof(timestamp_format) - 1] =
      '\0'; // Ensure null-termination
  if (multi_threaded_logging) {
    pthread_mutex_unlock(&log_mutex);
  }
}

void jdm_log_reset_timestamp_format(void) {
  jdm_log_set_timestamp_format(JDM_LOG_TIMESTAMP_FORMAT);
}

void jdm_log_enable_file_line_info(int enable) {
  if (multi_threaded_logging) {
    pthread_mutex_lock(&log_mutex);
  }
  enable_file_line_info = enable;
  if (multi_threaded_logging) {
    pthread_mutex_unlock(&log_mutex);
  }
}

void jdm_log_enable_thread_safe(int enable) {
  if (enable) {
    multi_threaded_logging = JDM_LOG_ENABLE_THREAD_SAFE;
    pthread_mutex_init(&log_mutex, NULL);
  } else {
    multi_threaded_logging = JDM_LOG_DISABLE_THREAD_SAFE;
    pthread_mutex_destroy(&log_mutex);
  }
}

void jdm_log_enable_thread_id(int enable) {
  if (multi_threaded_logging) {
    pthread_mutex_lock(&log_mutex);
  }
  log_thread_id = enable;
  if (multi_threaded_logging) {
    pthread_mutex_unlock(&log_mutex);
  }
}

void jdm_log_init() {
  // Initialize logging system resources if needed
  if (multi_threaded_logging) {
    pthread_mutex_init(&log_mutex, NULL);
  }
}

void jdm_log_cleanup() {
  // Clean up logging system resources if needed
  if (multi_threaded_logging) {
    pthread_mutex_destroy(&log_mutex);
  }
  if (log_file) {
    fclose(log_file);
    log_file = NULL;
  }
}
