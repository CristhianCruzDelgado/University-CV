# Requires the file where the calculate_mean method is
require_relative '../lib/statistics.rb'
require 'test/unit'

class TestMean < Test::Unit::TestCase
	def test_mean_with_positive_numbers
		numbers = [10, 20, 30, 40, 50]
		assert_in_delta 30.0, calculate_mean(numbers), 0.001
	end

	def test_mean_with_negative_numbers
		numbers = [-10, -20, -30]
		assert_in_delta -20.0, calculate_mean(numbers), 0.001
	end
	def test_mean_with_empty_array
		numbers = []
		assert_equal 0, calculate_mean(numbers)
	end
end
