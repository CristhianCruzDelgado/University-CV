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
    # @param name [String] Name of the operating room.
    # @param status [String] Status of the operating room.
    # @param equipment [Array] Available equipment.
    # @param type [String] Type, must be in {TYPES}.
    # @raise [TypeError] if any parameter does not have the expected type
    # @raise [ArgumentError] If the type is not valid.
    def initialize(id, name, status, equipment, type)
      raise TypeError, "type is not a String" unless String === type
      unless TYPES.include?(type)
        raise ArgumentError, "Invalid type: #{type}"
      end
      super(id, name, status, equipment)
      @type = type
    end

    # String representation of the biosafety operating room.
    #
    # @return [String] Name of the operating room.
    def to_s
      "#{@name}"
    end
  end
end
