# frozen_string_literal: true

module Healthcare
  # Represents an anesthesiologist within the healthcare staff.
  #
  # @since 1.0.0
  class Anesthesiologist < Staff
    # Initializes a new anesthesiologist.
    #
    # @param id [Integer] Identificador.
    # @param name [String] Name.
    # @param shift [String] Work shift.
    def initialize(id, name, shift)
      super(id, name, shift)
    end

    # String representation of the anesthesiologist.
    #
    # @return [String] Name of the anesthesiologist
    def to_s
      "#{@name}"
    end
  end
end