# frozen_string_literal: true

module Descriptive
  ##
  # Class that computes basic statistical measures
  # from a set of numeric data.
  #
  # It works with a {Descriptive::Dataset} object or with an `Array` of numbers.
  # Every statistical method is a class method.
  #
  # @example Basic use with an Array
  #   data = [1, 2, 3, 4, 5]
  #   Descriptive::Statistics.mean(Descriptive::Dataset.new(data)) # => 3.0
  #
  # @example Use with a Dataset object
  #   data = Descriptive::Dataset.new([1, 2, 3, 4, 5])
  #   Descriptive::Statistics.maximum(data) # => 5.0
  #
  class Statistics

    ##
    # Returns the associated {Descriptive::Dataset} object.
    # @return [Dataset] data set associated with the object.
    attr_reader :data

    ##
    # Initializes a new instance of the Statistics class.
    #
    # @param data [Array<Numeric>, Dataset] list of numbers or a {Dataset} object.
    # @raise [ArgumentError] if the input cannot be converted into a valid data set.
    #
    def initialize(data)
      if data.is_a?(Dataset)
        @data = data
      else
        @data = Dataset.new(data)
      end
    end

    ##
    # Text representation of the associated data set.
    #
    # @return [String] descriptive text of the object.
    #
    def to_s
      "Dataset: #{@data}"
    end

    ##
    # Computes the arithmetic mean of a data set.
    #
    # @param data [Dataset] object that holds the numeric values.
    # @return [Float] mean value, or `0.0` if the set is empty.
    #
    def self.mean(data)
      numbers = data.numbers
      return 0 if numbers.empty?

      Descriptive.sum(numbers) / numbers.length
    end

    ##
    # Computes the median of a data set.
    #
    # @param data [Dataset] object that holds the numeric values.
    # @return [Float] median of the values, or `0.0` if the set is empty.
    #
    def self.median(data)
      numbers = data.numbers
      return 0.0 if numbers.empty?

      s = numbers.sort
      n = s.length
      m = n / 2
      
      n.odd? ? s[m] : (s[m - 1] + s[m]) / 2.0
    end

    ##
    # Computes the mode of the data set.
    #
    # @param data [Dataset] object that holds the numeric values.
    # @return [Float, Array<Float>] most frequent value or values.
    #
    def self.mode(data)
      numbers = data.numbers
      return 0.0 if numbers.empty?

      frequencies = {}
      for n in numbers
        frequencies[n] = 0 unless frequencies.key?(n)
        frequencies[n] += 1
      end

      max_freq = 0
      for v in frequencies.values
        max_freq = v if v > max_freq
      end

      modes = []
      for k, v in frequencies
        modes << k if v == max_freq
      end

      modes.length == 1 ? modes[0] : modes
    end


    ##
    # Gets the maximum value of the data set.
    #
    # @param data [Dataset] object that holds the numeric values.
    # @return [Float] maximum value, or `0.0` if it is empty.
    #
    def self.maximum(data)
      numbers = data.numbers
      return 0.0 if numbers.empty?

      max = numbers[0]
      for n in numbers
        max = n if n > max
      end

      max
    end

    ##
    # Gets the minimum value of the data set.
    #
    # @param data [Dataset] object that holds the numeric values.
    # @return [Float] minimum value, or `0.0` if it is empty.
    #
    def self.minimum(data)
      numbers = data.numbers
      return 0.0 if numbers.empty?

      min = numbers[0]
      for n in numbers
        min = n if n < min
      end

      min
    end

    ##
    # Computes the standard deviation of the values.
    #
    # @param data [Dataset] object that holds the numeric values.
    # @return [Float] standard deviation, or `0.0` if it is empty.
    #
    def self.standard_deviation(data)
      numbers = data.numbers
      return 0.0 if numbers.empty?

      m = mean(data)
      sum = 0.0
      for n in numbers
        sum += (n - m)**2
      end

      Descriptive.square_root(sum / numbers.length)
    end

  end
end