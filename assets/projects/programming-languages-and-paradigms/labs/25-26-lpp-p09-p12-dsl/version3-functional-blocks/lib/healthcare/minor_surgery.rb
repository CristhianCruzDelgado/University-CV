# frozen_string_literal: true

module Healthcare
  # Represents a minor surgery within a surgical service.
  # Extends {SurgicalService} with specific equipment.
  # @since 1.0.0
  class MinorSurgery < SurgicalService
    # @return [String] Available local anesthesia systems.
    attr_reader :local_anesthesia_systems

    # @return [String] Available simple monitors.
    attr_reader :simple_monitors

    # Initializes a new minor surgery.
    #
    # @param id [Integer] Identifier of the service.
    # @param name [String] Name of the service.
    # @param operating_rooms [Array] Operating rooms of the service.
    # @param staff [Array] Assigned staff.
    # @param price [Integer] Price of the service.
    # @param local_anesthesia_systems [Integer] Local anesthesia systems.
    # @param simple_monitors [Integer] Simple monitors.
    # @raise [TypeError] if any parameter does not have the expected type
    def initialize(id, name, operating_rooms, staff, price,
                   local_anesthesia_systems,
                   simple_monitors)
      raise TypeError, "local anesthesia systems is not an Integer" unless Integer === local_anesthesia_systems
      raise TypeError, "simple monitors is not an Integer" unless Integer === simple_monitors
      super(id, name, operating_rooms, staff, price)
      @local_anesthesia_systems = local_anesthesia_systems
      @simple_monitors = simple_monitors
    end

    # Method that must return a string representation of MinorSurgery.
    #
    # @return [String] Name of the minor surgery
    def to_s
      "#{@name}"
    end

    def +(other)
      return nil unless other.is_a?(MinorSurgery)
      id = @id
      name = @name + " and " + other.name
      operating_rooms = @operating_rooms + other.operating_rooms
      staff = @staff + other.staff
      price = @price + other.price  
      local_anesthesia_systems = @local_anesthesia_systems + other.local_anesthesia_systems
      simple_monitors = @simple_monitors + other.simple_monitors
      MinorSurgery.new(id, name, operating_rooms, staff, price, local_anesthesia_systems, simple_monitors)
    end
  end
end