require_relative '../lib/statistics'
require 'test/unit'

class TestMedian < Test::Unit::TestCase
  def test_median_with_odd_count
    numbers = [3, 1, 2]
    assert_equal 2, calculate_median(numbers)
  end

  def test_median_with_even_count
    numbers = [4, 2, 1, 3]
    assert_in_delta 2.5, calculate_median(numbers), 0.001
  end

  def test_median_with_empty_array
    numbers = []
    assert_equal 0, calculate_median(numbers)
  end
end
