# Each test runs the program and checks its output.
function(add_power_test X Y EXPECTED)
  add_test(NAME power-${X}-${Y}
    COMMAND primitive-recursive-functions -x ${X} -y ${Y})
  set_tests_properties(power-${X}-${Y} PROPERTIES
    PASS_REGULAR_EXPRESSION "${EXPECTED}")
endfunction()

# power(x, 0) calls power, S o Z, Z and S.
add_power_test(0 0 "= 1\nFunction calls: 4\n")
add_power_test(5 0 "= 1\nFunction calls: 4\n")
add_power_test(0 3 "= 0\n")
add_power_test(1 7 "= 1\n")
add_power_test(2 10 "= 1024\n")
add_power_test(3 4 "= 81\n")
add_power_test(-1 2 "Not a natural number: -1")
add_power_test(2 3 "= 8\nFunction calls: 123\n")
add_power_test(1 5001 "The recursion is too deep")
