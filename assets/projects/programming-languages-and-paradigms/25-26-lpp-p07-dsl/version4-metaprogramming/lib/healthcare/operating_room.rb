# frozen_string_literal: true

module Healthcare
  # Represents an operating room within a healthcare facility.
  # Includes general information such as its status and the available equipment.
  #
  # @since 1.0.0
  class OperatingRoom
    include Comparable
    
    # Count of operating rooms created.
    #
    # @return [Integer]
    @@operating_room_count = 0

    # @return [Integer] Unique identifier of the operating room.
    attr_reader :id

    # @return [String] Name of the operating room.
    attr_reader :name

    # @return [String] Current status of the operating room (for example "Available", "Occupied").
    attr_reader :status

    # @return [Array] Equipment available in the operating room.
    attr_reader :equipment

    # Initializes a new instance of {OperatingRoom}.
    #
    # @param id [Integer] Identifier of the operating room.
    # @param name [String] Name of the operating room.
    # @param status [String] Status of the operating room.
    # @param equipment [Array] List of the available equipment.
    # @raise [TypeError] if any parameter does not have the expected type
    def initialize(id, name, status, equipment)
      @@operating_room_count += 1

      raise TypeError, "id is not an Integer" unless Integer === id
      raise TypeError, "name is not a String" unless String === name
      raise TypeError, "status is not a String" unless String === status
      raise TypeError, "equipment is not an Array" unless Array === equipment
      
      @id = id
      @name = name
      @status = status
      @equipment = equipment
    end

    # Adds an element to the equipment of the operating room
    #
    # @param element [String] Element to add to the equipment
    # @raise [TypeError] if element is not a Staff
    def add_equipment(element)
      raise TypeError, "element is not a Staff" unless Staff === element
      # to do: raise an error if the element is already in the equipment
      @equipment << element
    end
    
    # Creates and stores new equipment for the operating room
    #
    # @param equipment [Array<String>] New equipment
    # @raise [TypeError] if equipment is not an Array
    def create_equipment(equipment)
      raise TypeError, "equipment is not an Array" unless Array === equipment
      # to do: raise an error if the equipment already has elements
      @equipment = equipment
    end

    # String representation of the operating room.
    #
    # @return [String] Name of the operating room
    def to_s
      "#{@name}"
    end

    # Total count of operating rooms created.
    #
    # @return [Integer] Total number of {OperatingRoom} instances.
    def self.operating_room_count
      @@operating_room_count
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