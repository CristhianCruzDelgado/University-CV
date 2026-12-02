require_relative '../lib/statistics'
require 'test/unit'

class TestStandardDeviation < Test::Unit::TestCase
  def test_standard_deviation_basic
    numbers = [2, 4, 4, 4, 5, 5, 7, 9]
    assert_in_delta 2.0, calculate_standard_deviation(numbers), 0.001
  end

  def test_standard_deviation_zeros
    numbers = [0, 0, 0, 0]
    assert_in_delta 0.0, calculate_standard_deviation(numbers), 0.001
  end

  def test_standard_deviation_empty_array
    numbers = []
    assert_equal 0, calculate_standard_deviation(numbers)
  end
end
