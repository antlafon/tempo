#include <tap.h>
#include <stdlib.h>
#include <string.h>

#include "timeseries.h"

/**
* Tests the timeseries_intialize function
*/

void test_timeseries_initialize(void) {
  diag("Testing timeseries_initialize");

  //Setup
  struct Timeseries ts;

  memset(&ts, 0xFF, sizeof(struct Timeseries));

  timeseries_initialize(&ts);

  ok(ts.size == 0, "Size initialized to 0");
  ok(ts.capacity == 1, "Capacity initialized to 1");

  ok(ts.offsets != NULL, "Offsets pointer allocated");
  ok(ts.values != NULL, "Values pointer allocated");

  free(ts.offsets);
  free(ts.values);
}

int main(void) {
  test_timeseries_initialize();
  done_testing();
}
