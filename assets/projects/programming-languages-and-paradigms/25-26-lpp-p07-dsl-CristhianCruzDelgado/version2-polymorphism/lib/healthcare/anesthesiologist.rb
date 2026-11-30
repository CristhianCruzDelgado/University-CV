# frozen_string_literal: true

module Healthcare
  # Represents an anesthesiologist within the healthcare staff.
  # Extends {Staff} with the type of anesthesia it handles.
  #
  # @since 1.0.0
  class Anesthesiologist < Staff
    # @return [String] Type of anesthesia given by the specialist.
    attr_reader :anesthesia

    # Initializes a new anesthesiologist.
    #
    # @param id [Integer] Identificador.
    # @param name [String] Name.
    # @param shift [String] Work shift.
    # @param anesthesia [String] Type of anesthesia applied.
    #
    # @example Create an anesthesiologist
    #   Healthcare::Anesthesiologist.new(21, "Dr. Gómez", "Morning", "General")
    def initialize(id, name, shift, anesthesia)
      super(id, name, shift)
      @anesthesia = anesthesia
    end

    # String representation of the anesthesiologist.
    #
    # @return [String]
    def to_s
      ""
    end
  end
end