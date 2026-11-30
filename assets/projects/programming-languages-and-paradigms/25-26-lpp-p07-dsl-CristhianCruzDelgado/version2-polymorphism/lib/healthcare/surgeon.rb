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
    #
    # @example Create a surgeon
    #   Healthcare::Surgeon.new(40, "Dr. Morales", "Morning")
    def initialize(id, name, shift)
      super(id, name, shift)
    end

    # String representation of the surgeon.
    #
    # @return [String]
    def to_s
      ""
    end
  end
end