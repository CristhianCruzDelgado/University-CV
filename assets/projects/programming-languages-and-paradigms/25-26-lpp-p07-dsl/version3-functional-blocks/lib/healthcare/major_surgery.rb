# frozen_string_literal: true

module Healthcare
  # Represents a major surgery within a surgical service.
  # Extends {SurgicalService} with specific equipment.
  #
  # @since 1.0.0
  class MajorSurgery < SurgicalService
    # @return [String] Available advanced general anesthesia systems.
    attr_reader :advanced_general_anesthesia_systems

    # @return [String] Available multiparameter monitors.
    attr_reader :multiparameter_monitors

    # @return [String] Available resuscitation equipment.
    attr_reader :resuscitation_equipment

    # @return [String] Available mechanical ventilators.
    attr_reader :mechanical_ventilators

    # Initializes a new major surgery.
    #
    # @param id [Integer] Identifier of the service.
    # @param name [String] Name of the service.
    # @param operating_rooms [Array] Operating rooms of the service.
    # @param staff [Array] Assigned staff.
    # @param price [Integer] Price of the service.
    # @param advanced_general_anesthesia_systems [Integer] Advanced general anesthesia systems.
    # @param multiparameter_monitors [Integer] Multiparameter monitors.
    # @param resuscitation_equipment [Integer] Resuscitation equipment.
    # @param mechanical_ventilators [Integer] Mechanical ventilators.
    # @raise [TypeError] if any parameter does not have the expected type
    def initialize(id, name, operating_rooms, staff, price,
                advanced_general_anesthesia_systems,
                multiparameter_monitors,
                resuscitation_equipment,
                mechanical_ventilators)
      raise TypeError, "advanced general anesthesia systems is not an Integer" unless Integer === advanced_general_anesthesia_systems
      raise TypeError, "multiparameter monitors is not an Integer" unless Integer === multiparameter_monitors
      raise TypeError, "resuscitation equipment is not an Integer" unless Integer === resuscitation_equipment
      raise TypeError, "mechanical ventilators is not an Integer" unless Integer === mechanical_ventilators
      super(id, name, operating_rooms, staff, price)
      @advanced_general_anesthesia_systems = advanced_general_anesthesia_systems
      @multiparameter_monitors = multiparameter_monitors
      @resuscitation_equipment = resuscitation_equipment
      @mechanical_ventilators = mechanical_ventilators
    end

    # Method that must return a string representation of MajorSurgery.
    #
    # @return [String] Name of the major surgery
    def to_s
      "#{@name}"
    end

    def +(other)
      return nil unless other.is_a?(MajorSurgery)
      id = @id
      name = @name + " and " + other.name
      operating_rooms = @operating_rooms + other.operating_rooms
      staff = @staff + other.staff
      price = @price + other.price
      advanced_general_anesthesia_systems = @advanced_general_anesthesia_systems + other.advanced_general_anesthesia_systems
      multiparameter_monitors = @multiparameter_monitors + other.multiparameter_monitors
      resuscitation_equipment = @resuscitation_equipment + other.resuscitation_equipment
      mechanical_ventilators = @mechanical_ventilators + other.mechanical_ventilators
      MajorSurgery.new(id, name, operating_rooms, staff, price, advanced_general_anesthesia_systems, multiparameter_monitors, resuscitation_equipment, mechanical_ventilators)
    end
  end
end