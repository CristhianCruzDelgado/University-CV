# frozen_string_literal: true

module Healthcare
  # Represents a surgeon within the healthcare staff.
  #
  # @since 1.0.0
  class Surgeon < Staff
    # Initializes a new surgeon.
    #
    # @param id [Integer]
    # @param name [String]
    # @param shift [String]
    def initialize(id, name, shift)
      super(id, name, shift)
    end

    # String representation of the surgeon.
    #
    # @return [String] Name of the surgeon
    def to_s
      "#{@name}"
    end
  end
end