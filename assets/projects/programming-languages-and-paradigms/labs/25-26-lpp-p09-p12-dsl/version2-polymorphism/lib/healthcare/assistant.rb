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
    #
    # @raise [ArgumentError] If the specialty is not valid.
    #
    # @example Create an assistant
    #   Healthcare::Assistant.new(30, "Laura Rivas", "Afternoon", "surgical technologist")
    def initialize(id, name, shift, specialty)
      unless SPECIALTIES.include?(specialty)
        raise ArgumentError, "Invalid specialty: #{specialty}"
      end
      super(id, name, shift)
      @specialty = specialty
    end

    # String representation of the surgical assistant.
    #
    # @return [String]
    def to_s
      ""
    end
  end
end
