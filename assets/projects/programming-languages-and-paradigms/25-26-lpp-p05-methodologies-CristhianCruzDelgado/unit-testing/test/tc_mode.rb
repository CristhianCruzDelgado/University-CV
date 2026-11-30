require_relative '../lib/statistics'
require 'test/unit'

class TestMode < Test::Unit::TestCase
  def test_single_mode
    numbers = [1, 2, 2, 3]
    assert_equal 2, calculate_mode(numbers)
  end

  def test_multiple_modes
    numbers = [1, 2, 3, 1, 2, 3]
    assert_equal [1, 2, 3], calculate_mode(numbers).sort
  end

  def test_mode_empty_array
    numbers = []
    assert_equal 0, calculate_mode(numbers)
  end
end
