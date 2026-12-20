# Each test runs the simulator on a definition and checks its output.
function(add_word_test NAME CONFIG WORDS EXPECTED)
  add_test(NAME ${NAME}
    COMMAND pushdown-automaton
      -config ${PROJECT_SOURCE_DIR}/data/${CONFIG}.txt
      -trace n
      -in ${CMAKE_CURRENT_SOURCE_DIR}/words/${WORDS}.txt)
  set_tests_properties(${NAME} PROPERTIES PASS_REGULAR_EXPRESSION "${EXPECTED}")
endfunction()

function(add_invalid_test NAME EXPECTED)
  add_test(NAME invalid-${NAME}
    COMMAND pushdown-automaton
      -config ${CMAKE_CURRENT_SOURCE_DIR}/invalid/${NAME}.txt -trace n)
  set_tests_properties(invalid-${NAME} PROPERTIES
    PASS_REGULAR_EXPRESSION "${EXPECTED}")
endfunction()

add_word_test(anbn anbn ab
  "\nab ∈ L\naabb ∈ L\naab ∉ L\nabb ∉ L\n[.] ∉ L\nabc: The word has symbols")
add_word_test(grammar grammar ab
  "\nab ∈ L\naabb ∈ L\naab ∉ L\nabb ∉ L\n[.] ∈ L\nabc: The word has symbols")
add_word_test(even-palindromes even-palindromes binary
  "\n0110 ∈ L\n11 ∈ L\n010 ∉ L\n01 ∉ L\n[.] ∈ L")
add_word_test(abc-counter abc-counter abc
  "\nABC ∈ L\nAABCC ∈ L\nAABC ∉ L\nB ∉ L")

add_invalid_test(initial-state "q0 ∉ Q")
add_invalid_test(initial-stack-symbol "Z0 ∉ Γ")
add_invalid_test(transition-state "current state ∉ Q")
add_invalid_test(transition-input "input symbol ∉ Σ")
add_invalid_test(transition-push "pushed word ∉ Γ")
