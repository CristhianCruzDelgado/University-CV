# frozen_string_literal: true

module Healthcare
  # Represents a member of the healthcare staff.
  # Includes basic information such as identifier, name and shift.
  #
  # @since 1.0.0
  class Staff
    include Comparable
    
    # Total count of staff members created.
    #
    # @return [Integer]
    @@staff_count = 0

    # @return [Integer] Unique identifier of the staff member.
    attr_reader :id

    # @return [String] Name of the staff member.
    attr_reader :name

    # @return [String] Shift worked (for example "Morning", "Afternoon", "Night").
    attr_reader :shift

    # Initializes a new instance of {Staff}.
    #
    # @param id [Integer] Identificador.
    # @param name [String] Name of the staff member.
    # @param shift [String] Assigned shift.
    # @raise [TypeError] if any parameter does not have the expected type
    def initialize(id, name, shift)
      @@staff_count += 1

      raise TypeError, "id is not an Integer" unless Integer === id
      raise TypeError, "name is not a String" unless String === name
      raise TypeError, "shift is not a String" unless String === shift
      
      @id = id
      @name = name
      @shift = shift
    end

    # String representation of the staff member.
    #
    # @return [String] Name of the staff member
    def to_s
      "#{@name}"
    end

    # Returns the total number of staff members created.
    #
    # @return [Integer]
    def self.staff_count
      @@staff_count
    end

    # Compares this instance with another one by id.
    #
    # This method implements the `<=>` operator so that the class can
    # include `Comparable`. The comparison is based on the `id` attribute.
    #
    # @param other [Object] Another object with an `id` method that can be compared
    # @return [Integer, nil]
    #   -1 if self.id < other.id
    #    0 if self.id == other.id
    #    1 if self.id > other.id
    #    nil if other has no compatible `id` method
    def <=>(other)
      return nil unless other.respond_to?(:id)
      @id <=> other.id
    end
  end
end