# Each test runs the simulator on a definition and checks its output.
function(add_word_test CONFIG EXPECTED)
  add_test(NAME ${CONFIG}
    COMMAND turing-machine
      -config ${PROJECT_SOURCE_DIR}/data/${CONFIG}.txt
      -in ${CMAKE_CURRENT_SOURCE_DIR}/words/${CONFIG}.txt)
  set_tests_properties(${CONFIG} PROPERTIES
    PASS_REGULAR_EXPRESSION "${EXPECTED}")
endfunction()

function(add_invalid_test NAME EXPECTED)
  add_test(NAME invalid-${NAME}
    COMMAND turing-machine
      -config ${CMAKE_CURRENT_SOURCE_DIR}/invalid/${NAME}.txt)
  set_tests_properties(invalid-${NAME} PROPERTIES
    PASS_REGULAR_EXPRESSION "${EXPECTED}")
endfunction()

set(TAPES "[^\"]*")
add_word_test(designed-tm-1
  "\"ab\": accepted${TAPES}\"aabbb\": accepted${TAPES}\"aab\": rejected${TAPES}\"abba\": rejected${TAPES}\"\": rejected")
add_word_test(designed-tm-2
  "\"abbabaabb\": accepted in q6\n  Tape 1: _.1.1111_1111_${TAPES}\"aa\": accepted in q6\n  Tape 1: _.0._11_${TAPES}\"bb\": accepted in q6\n  Tape 1: _.1.1_0_")
add_word_test(odd-zeros
  "\"0\": accepted${TAPES}\"1001\": rejected${TAPES}\"10100\": accepted")
add_word_test(double
  "\"111\": accepted in q5\n  Tape 1: _.1.11111_")
add_word_test(contains-acb
  "\"bacba\": accepted${TAPES}\"abc\": rejected${TAPES}\"abd\": The symbol d")

add_invalid_test(blank-in-input-alphabet "b ∈ Σ")
add_invalid_test(initial-state "q0 ∉ Q")
add_invalid_test(movement "Invalid movement: X")
add_invalid_test(transition-read "read symbol ∉ Γ")
add_invalid_test(not-deterministic "it is not deterministic")
add_invalid_test(multitape-format "malformed transition|Invalid movement")
