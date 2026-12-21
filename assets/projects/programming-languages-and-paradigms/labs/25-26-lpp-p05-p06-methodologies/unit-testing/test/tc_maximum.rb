require_relative '../lib/statistics'
require 'test/unit'

class TestMaximum < Test::Unit::TestCase
  def test_positive_maximum
    numbers = [1, 5, 3, 9, 2]
    assert_equal 9, calculate_maximum(numbers)
  end

  def test_negative_maximum
    numbers = [-10, -5, -20]
    assert_equal -5, calculate_maximum(numbers)
  end

  def test_maximum_empty_array
    numbers = []
    assert_equal 0, calculate_maximum(numbers)
  end
end
