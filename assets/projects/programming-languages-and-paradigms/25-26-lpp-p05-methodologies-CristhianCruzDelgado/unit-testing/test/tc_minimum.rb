require_relative '../lib/statistics'
require 'test/unit'

class TestMinimum < Test::Unit::TestCase
  def test_positive_minimum
    numbers = [1, 5, 3, 9, 2]
    assert_equal 1, calculate_minimum(numbers)
  end

  def test_negative_minimum
    numbers = [-10, -5, -20]
    assert_equal -20, calculate_minimum(numbers)
  end

  def test_minimum_empty_array
    numbers = []
    assert_equal 0, calculate_minimum(numbers)
  end
end
