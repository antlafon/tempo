#include <tap.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include "timeseries.h"


/**
 * Tests the timeseries_initialize function
 */
void test_timeseries_initialize(void) {
  diag("Testing timeseries_initialize");

  // Setup
  struct Timeseries ts = {0};
  timeseries_initialize(&ts); 

  // Check 1: Verify the size is initialized to 0
  ok(ts.size == 0, "Size initialized to 0");

  // Check 2: Verify the capacity is initialized to 1
  ok(ts.capacity == 1, "Capacity initialized to 1");

  // Check 3: Verify the offsets pointer is allocated
  ok(ts.offsets != NULL, "Offsets pointer allocated");

  // Check 4: Verify the values pointer is allocated
  ok(ts.values != NULL, "Values pointer allocated");

  // Teardown
  timeseries_delete(&ts);
}


/**
 * Tests the timeseries_add_observation function
 */
void test_timeseries_add_observation(void) {
  diag("Testing timeseries_add_observation");

  // Setup
  struct Timeseries ts = {0};
  timeseries_initialize(&ts); 

  // Check 1: Adding the first observation
  timeseries_add_observation(&ts, 10, 100);
  ok(ts.size == 1, "Size is 1 after adding the first observation");
  ok(ts.offsets[0] == 10, "First offset is correct");
  ok(ts.values[0] == 100, "First value is correct");

  // Check 2: Adding a second observation with a larger offset
  timeseries_add_observation(&ts, 20, 200);
  ok(ts.size == 2, "Size is 2 after adding a second observation");
  ok(ts.offsets[1] == 20, "Second offset is correct");
  ok(ts.values[1] == 200, "Second value is correct");

  // Check 3: Adding an observation with a smaller offset (insert in the middle)
  timeseries_add_observation(&ts, 15, 150);
  ok(ts.size == 3, "Size is 3 after adding an observation with a smaller offset");
  ok(ts.offsets[0] == 10, "First offset is correct");
  ok(ts.offsets[1] == 15, "Second offset is correct after insertion");
  ok(ts.offsets[2] == 20, "Third offset is correct");
  ok(ts.values[0] == 100, "First value is correct");
  ok(ts.values[1] == 150, "Second value is correct after insertion");
  ok(ts.values[2] == 200, "Third value is correct");

  // Check 4: Adding an observation with a duplicate offset (should overwrite the value)
  timeseries_add_observation(&ts, 15, 250);
  ok(ts.size == 3, "Size remains 3 after adding an observation with an existing offset");
  ok(ts.offsets[1] == 15, "Offset remains the same");
  ok(ts.values[1] == 250, "Value at offset 15 is overwritten");

  // Check 5: Adding enough observations to trigger resizing
  timeseries_add_observation(&ts, 30, 300);
  timeseries_add_observation(&ts, 40, 400);
  timeseries_add_observation(&ts, 50, 500);
  ok(ts.size == 6, "Size is correct after adding more observations");
  ok(ts.capacity >= 6, "Capacity is resized correctly (should be at least 6)");

  // Teardown
  timeseries_delete(&ts);
}


/**
 * Tests the timeseries_min_value function
 */
void test_timeseries_min_value(void) {
  diag("Testing timeseries_min_value");

  // Setup
  struct Timeseries ts = {0};
  timeseries_initialize(&ts);

  // Check 1: Empty timeseries → INT_MAX expected
  int min_empty = timeseries_min_value(&ts);
  ok(min_empty == INT_MAX, "Min value of empty timeseries is INT_MAX");

  // Add observations
  timeseries_add_observation(&ts, 10, 50);
  timeseries_add_observation(&ts, 20, -10);
  timeseries_add_observation(&ts, 30, 100);

  // Check 2: Minimum among several values
  int min_val = timeseries_min_value(&ts);
  ok(min_val == -10, "Correct minimum value (-10) with multiple observations");

  // Teardown
  timeseries_delete(&ts);
}


/**
 * Tests the timeseries_max_value function
 */
void test_timeseries_max_value(void) {
  diag("Testing timeseries_max_value");

  // Setup
  struct Timeseries ts = {0};
  timeseries_initialize(&ts);

  // Check 1: Empty timeseries → INT_MIN expected
  int max_empty = timeseries_max_value(&ts);
  ok(max_empty == INT_MIN, "Max value of empty timeseries is INT_MIN");

  // Add observations
  timeseries_add_observation(&ts, 10, 50);
  timeseries_add_observation(&ts, 20, -10);
  timeseries_add_observation(&ts, 30, 100);

  // Check 2: Maximum among several values
  int max_val = timeseries_max_value(&ts);
  ok(max_val == 100, "Correct maximum value (100) with multiple observations");

  // Teardown
  timeseries_delete(&ts);
}



/**
 * Tests the timeseries_duration function
 */
void test_timeseries_duration(void) {
  diag("Testing timeseries_duration");

  // Setup
  struct Timeseries ts = {0};
  timeseries_initialize(&ts);

  // Set start datetime: 2023-01-01 00:00:00
  datetime_initialize(&ts.start_datetime, 2023, 1, 1, 0, 0, 0);

  // Add observations
  timeseries_add_observation(&ts, 10, 100);
  timeseries_add_observation(&ts, 40, 200);

  // Manually set expected last_datetime
  ts.last_datetime = datetime_copy(&ts.start_datetime);
  datetime_add_seconds(&ts.last_datetime, 40);

  // Duration should be 40 seconds
  unsigned int duration = timeseries_duration(&ts);
  ok(duration == 40, "Duration correctly computed as 40 seconds");

  // Teardown
  timeseries_delete(&ts);
}


/**
 * Tests the timeseries_amplitude function
 */
void test_timeseries_amplitude(void) {
  diag("Testing timeseries_amplitude");

  // Setup
  struct Timeseries ts = {0};
  timeseries_initialize(&ts);

  // Check 1: empty timeseries → amplitude = 0
  unsigned int amp_empty = timeseries_amplitude(&ts);
  ok(amp_empty == 0, "Amplitude of empty timeseries is 0");

  // Add observations
  timeseries_add_observation(&ts, 10, 50);
  timeseries_add_observation(&ts, 20, -10);
  timeseries_add_observation(&ts, 30, 100);

  // min = -10, max = 100 → amplitude = 110
  unsigned int amp = timeseries_amplitude(&ts);
  ok(amp == 110, "Correct amplitude (100 - (-10) = 110)");

  // Teardown
  timeseries_delete(&ts);
}


/**
 * Tests the timeseries_interpolation function
 */
void test_timeseries_interpolation(void) {
  diag("Testing timeseries_interpolation");

  // Setup
  struct Timeseries ts = {0};
  timeseries_initialize(&ts);

  // Start datetime: 2023-01-01T00:00:00
  datetime_initialize(&ts.start_datetime, 2023, 1, 1, 0, 0, 0);

  // Observations:
  // offset 0 → value 10
  // offset 10 → value 30
  // offset 20 → value 50
  timeseries_add_observation(&ts, 0, 10);
  timeseries_add_observation(&ts, 10, 30);
  timeseries_add_observation(&ts, 20, 50);

  // Manually set last_datetime (because set_last is private)
  ts.last_datetime = datetime_copy(&ts.start_datetime);
  datetime_add_seconds(&ts.last_datetime, 20);

  // ----------------------------------------------------------
  // Check 1: Exact match at start (offset = 0)
  // ----------------------------------------------------------
  struct Datetime t1 = datetime_copy(&ts.start_datetime);
  int v1 = timeseries_interpolation(&ts, &t1);
  ok(v1 == 10, "Exact match at start returns correct value (10)");
  datetime_delete(&t1);

  // ----------------------------------------------------------
  // Check 2: Exact match at offset 10
  // ----------------------------------------------------------
  struct Datetime t2 = datetime_copy(&ts.start_datetime);
  datetime_add_seconds(&t2, 10);
  int v2 = timeseries_interpolation(&ts, &t2);
  ok(v2 == 30, "Exact match at offset 10 returns correct value (30)");
  datetime_delete(&t2);

  // ----------------------------------------------------------
  // Check 3: Interpolation halfway between 10 and 20
  // offset 10 → value 30
  // offset 20 → value 50
  // offset 15 → midpoint → expected 40
  // ----------------------------------------------------------
  struct Datetime t3 = datetime_copy(&ts.start_datetime);
  datetime_add_seconds(&t3, 15);
  int v3 = timeseries_interpolation(&ts, &t3);
  ok(v3 == 40, "Interpolated midpoint value between 30 and 50 is 40");
  datetime_delete(&t3);

  // ----------------------------------------------------------
  // Check 4: Interpolation not at midpoint
  // offset = 12
  // (12 - 10) / (20 - 10) = 2/10 = 0.2
  // expected = 30 + 0.2*(50 - 30) = 30 + 4 = 34
  // ----------------------------------------------------------
  struct Datetime t4 = datetime_copy(&ts.start_datetime);
  datetime_add_seconds(&t4, 12);
  int v4 = timeseries_interpolation(&ts, &t4);
  ok(v4 == 34, "Interpolated value at offset 12 is 34");
  datetime_delete(&t4);

  // Teardown
  timeseries_delete(&ts);
}


int main(void) {
  test_timeseries_initialize();
  test_timeseries_add_observation();
  test_timeseries_min_value();
  test_timeseries_max_value();
  test_timeseries_duration();
  test_timeseries_amplitude();
  test_timeseries_interpolation();
  done_testing();
}
