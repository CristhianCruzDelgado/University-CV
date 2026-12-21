# frozen_string_literal: true

module Healthcare
  # Represents an operating room specialized in biosafety.
  # Specialized by cleanliness and sterility.
  #
  # @since 1.0.0
  class Biosafety < OperatingRoom
    # @return [String] Type of the operating room.
    attr_reader :type

    # Valid types for this category of operating room.
    #
    # @return [Array<String>]
    TYPES = [
      "ISO 5",
      "ISO 6",
      "ISO 7"
    ]

    # Initializes a biosafety operating room.
    #
    # @param id [Integer] Identificador.
    # @param status [String] Status of the operating room.
    # @param equipment [Array] Available equipment.
    # @param type [String] Type, must be in {TYPES}.
    #
    # @raise [ArgumentError] If the type is not valid.
    #
    # @example Create a biosafety operating room
    #   Healthcare::Biosafety.new(1, "Available", ["HEPA filter"], "ISO 5")
    def initialize(id, status, equipment, type)
      unless TYPES.include?(type)
        raise ArgumentError, "Invalid type: #{type}"
      end
      super(id, status, equipment)
      @type = type
    end

    # String representation of the biosafety operating room.
    #
    # @return [String] Descriptive string of the operating room.
    def to_s
      ""
    end
  end
end
