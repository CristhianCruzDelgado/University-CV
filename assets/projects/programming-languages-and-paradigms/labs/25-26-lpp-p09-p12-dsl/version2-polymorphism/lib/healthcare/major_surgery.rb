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
    # @param advanced_general_anesthesia_systems [String] Advanced general anesthesia systems.
    # @param multiparameter_monitors [String] Multiparameter monitors.
    # @param resuscitation_equipment [String] Resuscitation equipment.
    # @param mechanical_ventilators [String] Mechanical ventilators.
    def initialize(id, name, operating_rooms, staff, price,
                advanced_general_anesthesia_systems,
                multiparameter_monitors,
                resuscitation_equipment,
                mechanical_ventilators)
    super(id, name, operating_rooms, staff, price)
    @advanced_general_anesthesia_systems = advanced_general_anesthesia_systems
    @multiparameter_monitors = multiparameter_monitors
    @resuscitation_equipment = resuscitation_equipment
    @mechanical_ventilators = mechanical_ventilators
    end

    # Method that must return a string representation of MajorSurgery.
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