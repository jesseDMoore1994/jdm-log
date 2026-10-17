#include "jdm-log.h"
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define PASS 0
#define FAIL 1
#define NUM_THREADS 5

int test_log_levels(void) {
  // Log messages with different severity levels
  printf("Testing log levels...\n");
  printf("Start with default debug level:\n\n");
  JDM_LOG_DEBUG("This is a debug message.");
  JDM_LOG_INFO("This is an info message.");
  JDM_LOG_WARNING("This is a warning message.");
  JDM_LOG_ERROR("This is an error message.");
  JDM_LOG_NOTICE("This is a notice message.");
  printf("\n");

  // Change log level to INFO
  JDM_LOG_SET_INFO();
  printf("Changed log level to INFO:\n\n");
  JDM_LOG_DEBUG("This debug message should NOT appear.");
  JDM_LOG_INFO("This is an info message.");
  JDM_LOG_WARNING("This is a warning message.");
  JDM_LOG_ERROR("This is an error message.");
  JDM_LOG_NOTICE("This is a notice message.");
  printf("\n");

  // Change log level to WARNING
  JDM_LOG_SET_WARNING();
  printf("Changed log level to WARNING:\n\n");
  JDM_LOG_DEBUG("This debug message should NOT appear.");
  JDM_LOG_INFO("This info message should NOT appear.");
  JDM_LOG_WARNING("This is a warning message.");
  JDM_LOG_ERROR("This is an error message.");
  JDM_LOG_NOTICE("This is a notice message.");
  printf("\n");

  // Change log level to ERROR
  JDM_LOG_SET_ERROR();
  printf("Changed log level to ERROR:\n\n");
  JDM_LOG_DEBUG("This debug message should NOT appear.");
  JDM_LOG_INFO("This info message should NOT appear.");
  JDM_LOG_WARNING("This warning message should NOT appear.");
  JDM_LOG_ERROR("This is an error message.");
  JDM_LOG_NOTICE("This is a notice message.");
  printf("\n");

  // Change log level to NOTICE
  JDM_LOG_SET_NOTICE();
  printf("Changed log level to NOTICE:\n\n");
  JDM_LOG_DEBUG("This debug message should NOT appear.");
  JDM_LOG_INFO("This info message should NOT appear.");
  JDM_LOG_WARNING("This warning message should NOT appear.");
  JDM_LOG_ERROR("This error message should NOT appear.");
  JDM_LOG_NOTICE("This is a notice message.");
  printf("\n");

  // Reset log level to DEBUG for further tests
  JDM_LOG_SET_DEBUG();

  return PASS;
}

int test_log_colors(void) {
  // Enable color-coded output
  jdm_log_set_color(JDM_LOG_ENABLE_COLOR);
  printf("Testing log colors...\n");
  JDM_LOG_DEBUG("This is a debug message with color.");
  JDM_LOG_INFO("This is an info message with color.");
  JDM_LOG_WARNING("This is a warning message with color.");
  JDM_LOG_ERROR("This is an error message with color.");
  JDM_LOG_NOTICE("This is a notice message with color.");
  printf("\n");

  // Disable color-coded output
  jdm_log_set_color(JDM_LOG_DISABLE_COLOR);
  printf("Testing log colors after disabling:\n");
  JDM_LOG_DEBUG("This is a debug message without color.");
  JDM_LOG_INFO("This is an info message without color.");
  JDM_LOG_WARNING("This is a warning message without color.");
  JDM_LOG_ERROR("This is an error message without color.");
  JDM_LOG_NOTICE("This is a notice message without color.");
  printf("\n");

  // Re-enable color-coded output for further tests
  jdm_log_set_color(JDM_LOG_ENABLE_COLOR);

  return PASS;
}

int test_log_output(void) {
  jdm_log_set_output(JDM_LOG_OUTPUT_FILE, "test_log_output.log");
  printf("Testing log output to file...\n");
  JDM_LOG_DEBUG("This is a debug message to file.");
  JDM_LOG_INFO("This is an info message to file.");
  JDM_LOG_WARNING("This is a warning message to file.");
  JDM_LOG_ERROR("This is an error message to file.");
  JDM_LOG_NOTICE("This is a notice message to file.");
  printf("Log messages have been written to 'test_log_output.log'.\n\n");

  // print contents of log file to console
  FILE *log_file = fopen("test_log_output.log", "r");
  if (log_file) {
    char line[256];
    printf("Contents of 'test_log_output.log':\n");
    while (fgets(line, sizeof(line), log_file) != NULL) {
      // strip newline character for better formatting
      line[strcspn(line, "\n")] = 0;
      printf("\"%s\"\n", line);
    }
    fclose(log_file);
    // remove the log file after reading
    remove("test_log_output.log");
  } else {
    fprintf(stderr, "Failed to open log file for reading.\n");
    return FAIL;
  }
  printf("\n");

  // Reset log output to console for further tests
  jdm_log_set_output(JDM_LOG_OUTPUT_CONSOLE, NULL);
  return PASS;
}

int test_log_timestamps(void) {
  // set custom timestamp format
  printf("Testing custom log timestamps...\n");
  jdm_log_set_timestamp_format("%Y-%m-%d %H:%M:%S %Z");
  JDM_LOG_DEBUG("This is a debug message with custom timestamp format.");
  JDM_LOG_INFO("This is an info message with custom timestamp format.");
  printf("\n");
  jdm_log_reset_timestamp_format(); // reset to default format

  // test disabling timestamps
  printf("Testing log messages without timestamps...\n");
  jdm_log_enable_timestamps(JDM_LOG_DISABLE_TIMESTAMP);
  JDM_LOG_DEBUG("This is a debug message without timestamp.");
  JDM_LOG_INFO("This is an info message without timestamp.");
  printf("\n");
  jdm_log_enable_timestamps(JDM_LOG_ENABLE_TIMESTAMP); // re-enable timestamps

  return PASS;
}

int test_log_line_file_info(void) {
  // test disabling log line and file information
  printf("Testing disabling line and file information...\n");
  jdm_log_enable_file_line_info(JDM_LOG_DISABLE_FILE_LINE_INFO);
  JDM_LOG_DEBUG("This is a debug message without line and file information.");
  printf("\n");
  jdm_log_enable_file_line_info(JDM_LOG_ENABLE_FILE_LINE_INFO);

  return PASS;
}

int test_thread_safe_disable(void) {
  printf("Testing disabling thread safe logging ...\n");
  jdm_log_enable_thread_safe(JDM_LOG_DISABLE_THREAD_SAFE);
  JDM_LOG_DEBUG("This is a debug message without threading protections.");
  printf("\n");
  jdm_log_enable_thread_safe(JDM_LOG_ENABLE_THREAD_SAFE);

  return PASS;
}

int test_thread_id_disable(void) {
  printf("Testing disabling thread ID logging ...\n");
  jdm_log_enable_thread_id(JDM_LOG_DISABLE_THREAD_ID);
  JDM_LOG_DEBUG("This is a debug message without thread ID.");
  printf("\n");
  jdm_log_enable_thread_id(JDM_LOG_ENABLE_THREAD_ID);

  return PASS;
}

void *thread_logging_function(void *arg) {
  int thread_id = *((int *)arg);
  for (int i = 0; i < 10; i++) {
    JDM_LOG_INFO("Thread %d: Logging message %d", thread_id, i);
  }
  return NULL;
}

int test_thread_safe_logging(void) {
  // This function will create multiple threads that log messages concurrently
  // and check if the output is thread-safe (i.e., not interleaved).
  // The actual implementation of this test would involve creating threads,
  // logging messages, and verifying the output.
  // For simplicity, we will just print a message indicating the test is
  // running.
  printf("\t\tTesting thread-safe logging with %d threads...\n\n", NUM_THREADS);

  // Enable thread-safe logging
  jdm_log_enable_thread_safe(JDM_LOG_ENABLE_THREAD_SAFE);

  // Create threads
  pthread_t threads[NUM_THREADS];
  int thread_ids[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    thread_ids[i] = i;
    pthread_create(&threads[i], NULL, thread_logging_function, &thread_ids[i]);
  }
  // Wait for threads to finish
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  return PASS;
}

int test_thread_unsafe_logging(void) {
  // This function will create multiple threads that log messages concurrently
  // with thread-safe logging disabled, and check if the output is interleaved.
  printf("\n\t\tTesting thread-unsafe logging with %d threads...\n\n",
         NUM_THREADS);

  // Disable thread-safe logging
  jdm_log_enable_thread_safe(JDM_LOG_DISABLE_THREAD_SAFE);

  // Create threads
  pthread_t threads[NUM_THREADS];
  int thread_ids[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    thread_ids[i] = i;
    pthread_create(&threads[i], NULL, thread_logging_function, &thread_ids[i]);
  }
  // Wait for threads to finish
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }
  return PASS;
}

int main() {
  // Initialize logging system
  jdm_log_init();

  if (test_log_levels() != 0) {
    fprintf(stderr, "Log level test failed.\n");
    return 1;
  }

  if (test_log_colors() != 0) {
    fprintf(stderr, "Log color test failed.\n");
    return 1;
  }

  if (test_log_output() != 0) {
    fprintf(stderr, "Log output test failed.\n");
    return 1;
  }

  if (test_log_timestamps() != 0) {
    fprintf(stderr, "Log timestamp test failed.\n");
    return 1;
  }

  if (test_log_line_file_info() != 0) {
    fprintf(stderr, "Log line and file info test failed.\n");
    return 1;
  }

  if (test_thread_safe_disable() != 0) {
    fprintf(stderr, "Thread safe disable test failed.\n");
    return 1;
  }

  if (test_thread_id_disable() != 0) {
    fprintf(stderr, "Thread ID disable test failed.\n");
    return 1;
  }

  printf("All logging tests pass!\n");

  printf("This test program is to validate the threading safety of the logging "
         "system.\n");
  printf("We execute %d threads, each logging 10 messages.\n", NUM_THREADS);
  printf("First we execute the threads with thread-safe logging enabled, the "
         "results should be correct.\n");
  printf("Then we execute the threads with thread-safe logging disabled, the "
         "results may be interleaved and incorrect.\n\n");

  printf("This relies on the user to visually inspect the output to determine "
         "if the logging system is thread-safe or not.\n\n");

  if (test_thread_safe_logging() != 0) {
    fprintf(stderr, "Thread-safe logging test failed.\n");
    return 1;
  }

  if (test_thread_unsafe_logging() != 0) {
    fprintf(stderr, "Thread-unsafe logging test failed.\n");
    return 1;
  }

  // Clean up logging system
  jdm_log_cleanup();

  return 0;
}
