# frozen_string_literal: true

module Healthcare
  # Represents a surgical assistant within the healthcare staff.
  # Includes validation of the accepted specialties.
  #
  # @since 1.0.0
  class Assistant < Staff
    # @return [String] Specialty of the assistant.
    attr_reader :specialty

    # List of valid specialties for assistants.
    #
    # @return [Array<String>]
    SPECIALTIES = [
      "first surgical assistant",
      "surgical technologist",
      "nurse anesthetist"
    ]

    # Initializes a new assistant.
    #
    # @param id [Integer]
    # @param name [String]
    # @param shift [String]
    # @param specialty [String] Must be in {SPECIALTIES}.
    # @raise [TypeError] if any parameter does not have the expected type
    # @raise [ArgumentError] If the specialty is not valid.
    def initialize(id, name, shift, specialty)
      raise TypeError, "specialty is not a String" unless String === specialty
      unless SPECIALTIES.include?(specialty)
        raise ArgumentError, "Invalid specialty: #{specialty}"
      end
      super(id, name, shift)
      @specialty = specialty
    end

    # String representation of the surgical assistant.
    #
    # @return [String] Name of the assistant
    def to_s
      "#{@name}"
    end
  end
end
