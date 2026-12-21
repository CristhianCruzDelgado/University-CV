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
    # @param local_anesthesia_systems [String] Local anesthesia systems.
    # @param simple_monitors [String] Simple monitors.
    def initialize(id, name, operating_rooms, staff, price,
                   local_anesthesia_systems,
                   simple_monitors)
      super(id, name, operating_rooms, staff, price)
      @local_anesthesia_systems = local_anesthesia_systems
      @simple_monitors = simple_monitors
    end

    # Method that must return a string representation of MinorSurgery.
    #
    # @return [String]
    def to_s
      ""
    end

    def +(other)
      return nil unless other.is_a?(SurgicalService)
      @name += " and " + other.name
      @operating_rooms += other.operating_rooms
      @staff += other.staff
      @price += other.price      
      self
    end
  end
end