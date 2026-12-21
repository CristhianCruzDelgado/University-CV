# frozen_string_literal: true

module Healthcare
  # Represents other roles within the surgical staff,
  # such as circulating nurses, residents or students.
  # Extends the {Staff} class with specialty validation.
  #
  # @since 1.0.0
  class Other < Staff
    # @return [String] Specialty of the staff member.
    attr_reader :specialty

    # Valid specialties for this category of staff.
    #
    # @return [Array<String>]
    SPECIALTIES = [
      "circulating nurse",
      "resident",
      "student"
    ]

    # Initializes a new staff member of type "Other".
    #
    # @param id [Integer] Identifier of the staff member.
    # @param name [String] Name of the staff member.
    # @param shift [String] Assigned shift.
    # @param specialty [String] Specialty, must be in {SPECIALTIES}.
    #
    # @raise [ArgumentError] If the specialty is not valid.
    #
    # @example Create a resident
    #   Healthcare::Other.new(50, "Ana Torres", "Morning", "resident")
    def initialize(id, name, shift, specialty)
      unless SPECIALTIES.include?(specialty)
        raise ArgumentError, "Invalid specialty: #{specialty}"
      end
      super(id, name, shift)
      @specialty = specialty
    end

    # String representation of a staff member of type "Other".
    #
    # @return [String] Descriptive string of the staff member.
    def to_s
      ""
    end
  end
end