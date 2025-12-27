#!/usr/bin/env bats

setup() {
    root_dir="$(cd "$( dirname "$BATS_TEST_FILENAME" )/.." >/dev/null 2>&1 && pwd)"
    PATH="$root_dir/bin:$PATH"
    examples_dir="$root_dir/examples"
}

@test "gnuplot: generates valid script from text input" {
    # 1. Générer le script
    run tempo gnuplot < "$examples_dir/2.ts"
    [ "$status" -eq 0 ]
    
    # 2. Vérifier le contenu basique
    [[ "$output" =~ "set xdata time" ]]
    [[ "$output" =~ "plot \"-\"" ]]
    
    # 3. Vérifier que Gnuplot accepte le script (dry run)
    # On pipe la sortie de tempo directement dans gnuplot
    tempo gnuplot < "$examples_dir/2.ts" | gnuplot
}

@test "gnuplot: generates valid script from JSON input" {
    # Test avec l'option -J
    run tempo gnuplot -J < "$examples_dir/sample.json"
    [ "$status" -eq 0 ]
    
    [[ "$output" =~ "set xdata time" ]]
    
    # Vérification fonctionnelle avec gnuplot
    tempo gnuplot -J < "$examples_dir/sample.json" | gnuplot
}

@test "gnuplot: fails with invalid argument" {
    run tempo gnuplot extra_arg < "$examples_dir/2.ts"
    [ "$status" -eq 1 ]
    [[ "$output" =~ "too many arguments" ]]
}