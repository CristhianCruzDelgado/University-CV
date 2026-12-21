# frozen_string_literal: true

module Healthcare
  # Represents a functional operating room, specialized by the type
  # of procedure and the use of anesthesia.
  #
  # @since 1.0.0
  class Functional < OperatingRoom
    # @return [String] Grade of the operating room.
    attr_reader :grade

    # Valid grades for this category of operating room.
    #
    # @return [Array<String>]
    GRADES = [
      "Grade A",
      "Grade B",
      "Grade C"
    ]

    # Initializes a functional operating room.
    #
    # @param id [Integer] Identificador.
    # @param status [String] Status of the operating room.
    # @param equipment [Array] Available equipment.
    # @param grade [String] Grade, must be in {GRADES}.
    #
    # @raise [ArgumentError] If the grade is not valid.
    #
    # @example Create a functional operating room
    #   Healthcare::Functional.new(2, "Occupied", ["ECG"], "Grade A")
    def initialize(id, status, equipment, grade)
      unless GRADES.include?(grade)
        raise ArgumentError, "Invalid grade: #{grade}"
      end
      super(id, status, equipment)
      @grade = grade
    end

    # String representation of the functional operating room.
    #
    # @return [String] Descriptive string of the operating room.
    def to_s
      ""
    end
  end
end