# frozen_string_literal: true

module Healthcare
  # Statistics module with utilities for the healthcare system.
  # It holds the mean, median, mode, maximum, minimum and standard deviation
  module Utilities
    # Computes the mean of a data set filtered by a block.
    # @param data [Array<Float>] Array of numbers
    # @yield [Float] Block that filters the data
    # @return [Float, nil] Mean of the filtered data, or nil if there is no mean
    def self.mean(data, &block)
      statistic = compose_statistic(calculate_mean)
      statistic.call(data, &block)
    end

    # Computes the median of a data set filtered by a block.
    # @param data [Array<Float>] Array of numbers
    # @yield [Float] Block that filters the data
    # @return [Float, nil] Median of the filtered data, or nil if there is no median
    def self.median(data, &block)
      statistic = compose_statistic(calculate_median)
      statistic.call(data, &block)
    end

    # Computes the mode of a data set filtered by a block.
    # @param data [Array<Float>] Array of numbers
    # @yield [Float] Block that filters the data
    # @return [Float, nil] Mode of the filtered data, or nil if there is no mode
    def self.mode(data, &block)
      statistic = compose_statistic(calculate_mode)
      statistic.call(data, &block)
    end

    # Computes the maximum of a data set filtered by a block.
    # @param data [Array<Float>] Array of numbers
    # @yield [Float] Block that filters the data
    # @return [Float, nil] Maximum of the filtered data, or nil if there is no maximum
    def self.maximum(data, &block)
      statistic = compose_statistic(calculate_maximum)
      statistic.call(data, &block)
    end

    # Computes the minimum of a data set filtered by a block.
    # @param data [Array<Float>] Array of numbers
    # @yield [Float] Block that filters the data
    # @return [Float, nil] Minimum of the filtered data, or nil if there is no minimum
    def self.minimum(data, &block)
      statistic = compose_statistic(calculate_minimum)
      statistic.call(data, &block)
    end

    # Computes the standard deviation of a data set filtered by a block.
    # @param data [Array<Float>] Array of numbers
    # @yield [Float] Block that filters the data
    # @return [Float, nil] Standard deviation of the filtered data, or nil if there is none
    def self.standard_deviation(data, &block)
      statistic = compose_statistic(calculate_deviation)
      statistic.call(data, &block)
    end

    # Function composition to compute statistics
    # Creates a composed function that filters and then applies an operation
    def self.compose_statistic(operation)
      ->(data, &predicate) do
        filtered_data = predicate ? data.select(&predicate) : data
        filtered_data.empty? ? nil : operation.call(filtered_data)
      end
    end

    # @return [Proc] Lambda that performs the statistical operation
    def self.calculate_mean
      ->(data) do 
        data.empty? ? nil : data.sum.to_f / data.size
      end
    end

    # @return [Proc] Lambda that computes the median
    def self.calculate_median
      ->(data) do
        return nil if data.empty?
        sorted = data.sort
        len = sorted.length
        if len.odd?
          sorted[len / 2].to_f
        else
          (sorted[len / 2 - 1] + sorted[len / 2]).to_f / 2
        end
      end
    end

    # @return [Proc] Lambda that performs the statistical operation
    def self.calculate_mode
      ->(data) do
        return nil if data.empty?
        data.tally
          .max_by(&:last)       
          &.first
      end
    end

    # @return [Proc] Lambda that performs the statistical operation
    def self.calculate_maximum
      ->(data) do 
        data.empty? ? nil : data.max
      end
    end

    # @return [Proc] Lambda that performs the statistical operation
    def self.calculate_minimum
      ->(data) do 
        data.empty? ? nil : data.min
      end
    end

    # @return [Proc] Lambda that performs the statistical operation
    def self.calculate_deviation
      ->(data) do
        return nil if data.empty? || data.size == 1
        mean = data.sum.to_f / data.size
        summation = data.reduce(0) { |sum, value| sum + (value - mean)**2 }
        Math.sqrt(summation / data.size)
      end
    end
  end
end
