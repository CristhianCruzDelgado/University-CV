# frozen_string_literal: true

require "test_helper"

class DescriptiveTest < Test::Unit::TestCase
  def setup
    data = [1.0, 2.0, 3.0, 4.0, 5.0, 5.0, 6.0, 7.0, 8.0, 9.0]
    @positive_numbers = Descriptive::Dataset.new(data)
    @positive_statistics = Descriptive::Statistics.new(@positive_numbers)

    data = [-1.0, -2.0, -3.0, -4.0, -5.0, -5.0, -6.0, -7.0, -8.0, -9.0]
    @negative_numbers = Descriptive::Dataset.new(data)
    @negative_statistics = Descriptive::Statistics.new(@negative_numbers)

    data = []
    @empty_numbers = Descriptive::Dataset.new(data)
    @empty_statistics = Descriptive::Statistics.new(@empty_numbers)
  end

  test "VERSION" do
    assert do
      ::Descriptive.const_defined?(:VERSION)
    end
  end

  test "test_instance_data" do
    assert_instance_of Descriptive::Dataset, @positive_numbers
    assert_instance_of Descriptive::Dataset, @negative_numbers
    assert_instance_of Descriptive::Dataset, @empty_numbers
  end

  test "test_instance_descriptive" do
    assert_instance_of Descriptive::Statistics, @positive_statistics
    assert_instance_of Descriptive::Statistics, @negative_statistics
    assert_instance_of Descriptive::Statistics, @empty_statistics
  end

  test "test_getter_data" do
    assert_equal [1.0,2.0,3.0,4.0,5.0,5.0,6.0,7.0,8.0,9.0], @positive_numbers.numbers
    assert_equal [-1.0,-2.0,-3.0,-4.0,-5.0,-5.0,-6.0,-7.0,-8.0,-9.0], @negative_numbers.numbers
    assert_equal [], @empty_numbers.numbers
  end

  test "test_getter_statistics" do
    assert_equal [1.0,2.0,3.0,4.0,5.0,5.0,6.0,7.0,8.0,9.0], @positive_statistics.data.numbers
    assert_equal [-1.0,-2.0,-3.0,-4.0,-5.0,-5.0,-6.0,-7.0,-8.0,-9.0], @negative_statistics.data.numbers
    assert_equal [], @empty_statistics.data.numbers
  end

  test "test_to_s_data" do
    assert_respond_to @positive_numbers, :to_s
    puts @positive_numbers.to_s
    assert_respond_to @negative_numbers, :to_s
    assert_respond_to @empty_numbers, :to_s
  end

  test "test_to_s_statistics" do
    assert_respond_to @positive_statistics, :to_s
    puts @positive_statistics.to_s
    assert_respond_to @negative_statistics, :to_s
    assert_respond_to @empty_statistics, :to_s
  end

  test "test_mean_statistics" do
    assert_in_delta 5.0, Descriptive::Statistics.mean(@positive_numbers), Descriptive::DELTA
    assert_in_delta -5.0, Descriptive::Statistics.mean(@negative_numbers), Descriptive::DELTA
    assert_in_delta 0.0, Descriptive::Statistics.mean(@empty_numbers), Descriptive::DELTA
  end

  test "test_median_statistics" do
    assert_in_delta 5.0, Descriptive::Statistics.median(@positive_numbers), Descriptive::DELTA
    assert_in_delta -5.0, Descriptive::Statistics.median(@negative_numbers), Descriptive::DELTA
    assert_in_delta 0.0, Descriptive::Statistics.median(@empty_numbers), Descriptive::DELTA
  end

  test "test_mode_statistics" do
    assert_in_delta 5.0, Descriptive::Statistics.mode(@positive_numbers), Descriptive::DELTA
    assert_in_delta -5.0, Descriptive::Statistics.mode(@negative_numbers), Descriptive::DELTA
    assert_in_delta 0.0, Descriptive::Statistics.mode(@empty_numbers), Descriptive::DELTA
  end

  test "test_maximum_statistics" do
    assert_in_delta 9.0, Descriptive::Statistics.maximum(@positive_numbers), Descriptive::DELTA
    assert_in_delta -1.0, Descriptive::Statistics.maximum(@negative_numbers), Descriptive::DELTA
    assert_in_delta 0.0, Descriptive::Statistics.maximum(@empty_numbers), Descriptive::DELTA
  end

  test "test_minimum_statistics" do
    assert_in_delta 1.0, Descriptive::Statistics.minimum(@positive_numbers), Descriptive::DELTA
    assert_in_delta -9.0, Descriptive::Statistics.minimum(@negative_numbers), Descriptive::DELTA
    assert_in_delta 0.0, Descriptive::Statistics.minimum(@empty_numbers), Descriptive::DELTA
  end

  test "test_standard_deviation_statistics" do
    assert_in_delta 2.449, Descriptive::Statistics.standard_deviation(@positive_numbers), Descriptive::DELTA
    assert_in_delta 2.449, Descriptive::Statistics.standard_deviation(@negative_numbers), Descriptive::DELTA
    assert_in_delta 0.0, Descriptive::Statistics.standard_deviation(@empty_numbers), Descriptive::DELTA
  end

end
