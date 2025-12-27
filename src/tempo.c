#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "timeseries.h"
#include "validation.h"

// Constants
// ---------

#define HELP "Usage: tempo SUBCOMMAND [options]\n\
Displays information about a timeseries.\n\
\n\
SUBCOMMAND is mandatory and must take one of the following values:\n\
  describe: describes the timeseries\n\
    -J|--from-json: read input as JSON\n\
  gnuplot: generates a Gnuplot script for the timeseries\n\
    -J|--from-json: read input as JSON\n\
  help: shows this message\n\
  interpolate: list the interpolations of the timeseries\n\
    -s|--step DURATION: the duration of each interpolation step\n\
    -J|--from-json: read input as JSON\n\
  show: list the observations of the timeseries\n\
    -J|--from-json: read input as JSON\n\
A timeseries is a text stream that must satisfy the following syntax:\n\
\n\
  1. The first line must contain a valid reference datetime with format\n\
       YYYY-mm-DDTHH:MM:SS\n\
     where YYYY are the 4 digits for the year,\n\
           mm are the 2 digits for the month,\n\
           DD are the 2 digits for the day,\n\
           HH are the 2 digits for the hour,\n\
           MM are the 2 digits for the minutes and\n\
           SS are the 2 digits for the seconds\n\
  2. Each of the remaining line must contain an observation, given with the\n\
     format\n\
       OFFSET VALUE\n\
     where OFFSET is a positive integer indicating the number of seconds offset\n\
                  with respect to the reference datetime and\n\
           VALUE is an integer\n"

// Helpers
// -------

/**
 * Checks if the -J or --from-json flag is present in the arguments
 *
 * @param argc  The argument count
 * @param argv  The argument values
 * @return      true if the flag is present, false otherwise
 */
bool has_json_flag(int argc, char* argv[]) {
  for (int i = 2; i < argc; ++i) {
    if (strcmp(argv[i], "-J") == 0 || strcmp(argv[i], "--from-json") == 0) {
      return true;
    }
  }
  return false;
}

// Subcommands
// -----------

/**
 * Runs the 'describe' subcommand
 * * @param from_json  Indicates if the input is in JSON format
 */
void run_describe(bool from_json) {
  struct Timeseries timeseries;
  if (from_json) {
    timeseries_initialize_from_json_stdin(&timeseries);
  } else {
    timeseries_initialize_from_stdin(&timeseries);
  }
  timeseries_print_stats(&timeseries);
  timeseries_delete(&timeseries);
}

/**
 * Retrieves the interpolation step from argc and argv
 * Ignores the -J/--from-json flag
 */
unsigned int interpolation_step(int argc, char* argv[]) {
  unsigned int step = 1; // Default step
  
  for (int i = 2; i < argc; ++i) {
    if (strcmp(argv[i], "-J") == 0 || strcmp(argv[i], "--from-json") == 0) {
      continue;
    }

    if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--step") == 0) {
      if (i + 1 >= argc) {
        report_wrong_option("-s or --step argument missing");
      }
      
      const char* string_duration = argv[i + 1];
      char unit;

      if (sscanf(string_duration, "%u%c", &step, &unit) != 2 ||
          (unit != 's' && unit != 'm' && unit != 'h')) {
        report_invalid_format_duration(string_duration);
      }
      
      if (unit == 'm') step *= 60;
      else if (unit == 'h') step *= 3600;
      
      i++;
    } else {
      report_too_many_arguments("interpolate");
    }
  }
  return step;
}

/**
 * Runs the 'interpolate' subcommand
 *
 * @param step       The interpolation step (in seconds)
 * @param from_json  Indicates if the input is in JSON format
 */
void run_interpolate(unsigned int step, bool from_json) {
  struct Timeseries timeseries;
  if (from_json) {
    timeseries_initialize_from_json_stdin(&timeseries);
  } else {
    timeseries_initialize_from_stdin(&timeseries);
  }
  timeseries_print_interpolations(&timeseries, step);
  timeseries_delete(&timeseries);
}

/**
 * Runs the 'show' subcommand
 * @param from_json  Indicates if the input is in JSON format
 */
void run_show(bool from_json) {
  struct Timeseries timeseries;
  if (from_json) {
    timeseries_initialize_from_json_stdin(&timeseries);
  } else {
    timeseries_initialize_from_stdin(&timeseries);
  }
  timeseries_print_observations(&timeseries);
  timeseries_delete(&timeseries);
}

/**
 * Runs the 'gnuplot' subcommand
 *
 * @param from_json  Indicates if the input is in JSON format
 */
void run_gnuplot(bool from_json) {
  struct Timeseries timeseries;
  if (from_json)
    timeseries_initialize_from_json_stdin(&timeseries);
  else
    timeseries_initialize_from_stdin(&timeseries);

  timeseries_print_gnuplot(&timeseries);
  timeseries_delete(&timeseries);
}

// Main
// ----

/**
 * Main function
 *
 * @param argc  The number of parsed arguments
 * @param argv  The arguments
 * @return      0 if usage is normal, 1 otherwise
 */
int main(int argc, char *argv[]) {
  if (argc < 2)
    report_subcommand_is_mandatory();

  const char* subcommand = argv[1];
  bool from_json = has_json_flag(argc, argv);

  if (strcmp(subcommand, "describe") == 0) {
    if (argc > (from_json ? 3 : 2))
      report_too_many_arguments("describe");
    run_describe(from_json);

  } else if (strcmp(subcommand, "gnuplot") == 0) {
   if (argc > (from_json ? 3 : 2))
     report_too_many_arguments("gnuplot");
   run_gnuplot(from_json);
   
  } else if (strcmp(subcommand, "help") == 0) {
    check_if_too_many_arguments(argc, "help");
    printf(HELP);

  } else if (strcmp(subcommand, "interpolate") == 0) {
    unsigned int step = interpolation_step(argc, argv);
    run_interpolate(step, from_json);

  } else if (strcmp(subcommand, "show") == 0) {
    if (argc > (from_json ? 3 : 2))
      report_too_many_arguments("show");
    run_show(from_json);

  } else {
    report_unrecognized_subcommand(subcommand);
  }

  return 0;
}
