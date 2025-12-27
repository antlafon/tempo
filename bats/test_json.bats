#!/usr/bin/env bats

setup() {
    # 1. Dynamically find the project root
    root_dir="$(cd "$( dirname "$BATS_TEST_FILENAME" )/.." >/dev/null 2>&1 && pwd)"
    
    # 2. Add bin to PATH so we can call 'tempo' directly
    PATH="$root_dir/bin:$PATH"
    
    # 3. Define where the examples are
    examples_dir="$root_dir/examples"
}

# -----------------------------------------------------------------------------
# Positive Tests (Using examples/sample.json)
# -----------------------------------------------------------------------------

@test "describe: works with --from-json flag" {
    # We redirect the file content into the command
    run tempo describe --from-json < "$examples_dir/sample.json"
    
    [ "$status" -eq 0 ]
    # Updated assertions based on sample.json content (6 items, Sep 2025)
    [[ "$output" =~ "Domain: [2025-09-01T00:00:00, 2025-09-02T16:00:00]" ]]
    [[ "$output" =~ "Size: 6" ]]
    [[ "$output" =~ "Duration: 144000" ]]
}

@test "describe: works with -J short flag" {
    run tempo describe -J < "$examples_dir/sample.json"
    
    [ "$status" -eq 0 ]
    [[ "$output" =~ "Size: 6" ]]
}

@test "show: lists observations correctly from JSON" {
    run tempo show -J < "$examples_dir/sample.json"
    
    [ "$status" -eq 0 ]
    # Checking the first and last observation from sample.json
    [[ "$output" =~ "2025-09-01T00:00:00 10" ]]
    [[ "$output" =~ "2025-09-02T16:00:00 25" ]]
}

@test "interpolate: works with JSON input" {
    # Interpolating sample.json (step 1h = 3600s)
    run tempo interpolate -s 1h -J < "$examples_dir/sample.json"
    
    [ "$status" -eq 0 ]
    # Check that it produced output (validating specific math is optional here)
    [[ "$output" =~ "2025-09-01T01:00:00" ]]
}

# -----------------------------------------------------------------------------
# Negative Tests (Keep using inline strings)
# -----------------------------------------------------------------------------
# We keep using inline strings here because sample.json is VALID.
# To test errors, we need to artificially create BAD input.

@test "error: invalid JSON syntax is reported" {
    run bash -c "echo '{ bad json ' | tempo describe -J"
    [ "$status" -eq 2 ]
    [[ "$output" =~ "error: json parsing error" ]]
}

@test "error: JSON missing 'origin' field" {
    local BAD_JSON='{ "observations": [] }'
    run bash -c "echo '$BAD_JSON' | tempo describe -J"
    [ "$status" -eq 2 ]
    [[ "$output" =~ "error: invalid datetime format" ]]
}

@test "error: JSON missing 'observations' field" {
    local BAD_JSON='{ "origin": "2025-01-01T12:00:00" }'
    run bash -c "echo '$BAD_JSON' | tempo describe -J"
    [ "$status" -eq 2 ]
    [[ "$output" =~ "error: json parsing error" ]]
}

@test "error: JSON contains negative offset" {
    local NEGATIVE_OFFSET='{
      "origin": "2025-01-01T12:00:00",
      "observations": [ {"offset": -100, "value": 10} ]
    }'
    run bash -c "echo '$NEGATIVE_OFFSET' | tempo describe -J"
    [ "$status" -eq 2 ]
    [[ "$output" =~ "error: invalid offset" ]]
}