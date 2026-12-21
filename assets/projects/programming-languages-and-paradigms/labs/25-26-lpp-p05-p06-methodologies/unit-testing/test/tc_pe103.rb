require_relative '../lib/statistics.rb'
require 'test/unit'

class TestMean < Test::Unit::TestCase
	def test_mean_pe103
		numbers = [10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 10, 20, 20]
		assert_in_delta 46.15, calculate_mean(numbers), 0.01
	end

	def test_mode_pe103
		numbers = [10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 10, 20, 20]
		assert_in_delta 20, calculate_mode(numbers)
	end
end
