# frozen_string_literal: true

module Healthcare
  # DSL class to define surgical services declaratively.
  # It configures major and minor surgeries with their equipment,
  # staff and operating rooms through a DSL (Domain Specific Language).
  #
  # @example Create a major surgical service
  #   SurgicalDsl.new(1, "Cardiac surgery") do
  #     type :major
  #     price 15000.0
  #     equipment do
  #       general_anesthesia_system 2
  #       multiparameter_monitors 3
  #     end
  #     operating_room(id: 1, name: "Operating room 1A", type: "ISO 5", status: "free") do
  #       staff(id: 101, name: "Dr. García", shift: "morning", specialty: "surgeon")
  #     end
  #   end
  #
  # @example Create a minor surgical service
  #   SurgicalDsl.new(2, "Simple extraction") do
  #     type :minor
  #     price 500.0
  #     local_anesthesia_system 1
  #     operating_room(id: 2, name: "Consulting room 2B", type: "Grade A", status: "free")
  #   end
  #
  # @attr_reader [Healthcare::SurgicalService] surgical_service Service created
  class SurgicalDSL
    attr_reader :surgical_service

    # Predefined validations for the DSL attributes.
    # Each key is an attribute type and holds a lambda
    # that checks whether the value is correct.
    #
    # @return [Hash<Symbol, Proc>] Hash of validations
    VALIDATIONS = {
      type: ->(t) { %i[major minor].include?(t) },
      price: ->(p) { p.is_a?(Float) && p >= 1.0 },
      number: ->(n) { n.is_a?(Integer) && n >= 1 },
      shift: ->(t) { %w[morning afternoon].include?(t) },
      status: ->(e) { %w[free occupied].include?(e) },
      operating_room_type: ->(t) { ["ISO 5", "ISO 6", "ISO 7", "Grade A", "Grade B", "Grade C"].include?(t) }
    }.freeze

    # Initializes a new DSL for a surgical service.
    #
    # @param id [Integer] Unique identifier of the service
    # @param name [String] Descriptive name of the service
    # @yield [self] Block with the DSL configuration of the service
    #
    # @raise [ArgumentError] If any parameter does not pass the validations
    def initialize(id, name, &block)
      @id, @name = id, name
      @type, @price = nil, 1.0
      @equipment, @current_operating_room = {}, nil
      @operating_room_list, @staff_list = [], []
      
      instance_eval(&block) if block_given?

      create_service
    end

    def type(type)
      validate(:type, type)
      @type = type
    end

    def price(price)
      validate(:price, price)
      @price = price
    end

    # DSL block to define the equipment as a group.
    #
    # @yield [self] Block with equipment methods
    # @example
    #   equipment do
    #     general_anesthesia_system 2
    #     multiparameter_monitors 3
    #   end
    def equipment(&block)
      instance_eval(&block) if block_given?
    end

    # Direct equipment methods
    def general_anesthesia_system(number)
      validate(:number, number)
      @equipment[:general_anesthesia_system] = number
    end

    def multiparameter_monitors(number)
      validate(:number, number)
      @equipment[:multiparameter_monitors] = number
    end

    def resuscitation_equipment(number)
      validate(:number, number)
      @equipment[:resuscitation_equipment] = number
    end

    def mechanical_ventilator(number)
      validate(:number, number)
      @equipment[:mechanical_ventilator] = number
    end

    def local_anesthesia_system(number)
      validate(:number, number)
      @equipment[:local_anesthesia_system] = number
    end

    def simple_monitors(number)
      validate(:number, number)
      @equipment[:simple_monitors] = number
    end

    # Defines an operating room for the service.
    #
    # @param hash [Hash] Parameters of the operating room
    # @option hash [Integer] :id Identifier of the operating room
    # @option hash [String] :name Name of the operating room
    # @option hash [String] :type Type by standard ("ISO 5", "ISO 6", "ISO 7", "Grade A", "Grade B", "Grade C")
    # @option hash [String] :status Current status ("free" or "occupied")
    # @yield [self] Optional block to add staff directly to the operating room
    # @return [Healthcare::Biosafety, Healthcare::Functional] Operating room created
    # @raise [ArgumentError] If any parameter is not valid
    #
    # @note ISO operating rooms are created as Biosafety, the others as Functional
    def operating_room(hash, &block)
      validate(:operating_room_type, hash[:type])
      validate(:status, hash[:status])
      
      @current_operating_room = hash[:type].include?("ISO") ?
        Healthcare::Biosafety.new(hash[:id], hash[:name], hash[:status], [], hash[:type]) :
        Healthcare::Functional.new(hash[:id], hash[:name], hash[:status], [], hash[:type])
      
      instance_eval(&block) if block_given?
      @operating_room_list << @current_operating_room
      @current_operating_room = nil
    end

    # Adds staff to the surgical service or to the current operating room.
    #
    # @param hash [Hash] Parameters of the staff member
    # @option hash [Integer] :id Identifier of the staff member
    # @option hash [String] :name Name of the staff member
    # @option hash [String] :shift Work shift ("morning" or "afternoon")
    # @option hash [String] :specialty Specialty ("anesthesiologist", "assistant", "surgeon", "other")
    # @return [Healthcare::Staff] Staff member created
    # @raise [ArgumentError] If any parameter is not valid
    #
    # @note If an operating room is being defined, the staff member is assigned to it
    def staff(hash)
      validate(:shift, hash[:shift])
      
      staff = case hash[:specialty]
                when "anesthesiologist"
                  Healthcare::Anesthesiologist.new(hash[:id], hash[:name], hash[:shift])
                when "assistant"
                  Healthcare::Assistant.new(hash[:id], hash[:name], hash[:shift], "first surgical assistant")
                when "surgeon"
                  Healthcare::Surgeon.new(hash[:id], hash[:name], hash[:shift])
                when "other"
                  Healthcare::Other.new(hash[:id], hash[:name], hash[:shift], "circulating nurse")
                else
                  raise ArgumentError, "invalid specialty #{hash[:specialty]}"
                end
      
      @current_operating_room&.add_equipment(staff)
      @staff_list << staff
    end

    # Creates the final surgical service object from the DSL configuration.
    #
    # @return [Healthcare::MajorSurgery, Healthcare::MinorSurgery, nil] Service created
    # @return [nil] If the type of surgery has not been defined
    #
    # @note It must be called automatically when the configuration ends
    def create_service
      if @type.nil? 
        return nil
      end
      if @type == :major
        Healthcare::MajorSurgery.new(@id, @name, @operating_room_list, @staff_list, @price, @equipment[:general_anesthesia_system],
                                     @equipment[:multiparameter_monitors], @equipment[:resuscitation_equipment], @equipment[:mechanical_ventilator])
      else
        Healthcare::MinorSurgery.new(@id, @name, @operating_room_list, @staff_list, @price, @equipment[:local_anesthesia_system],
                                     @equipment[:simple_monitors])
      end
    end

    # String representation of the configured surgical service.
    #
    # @return [String] Detailed description of the service with all its parts
    def to_s
      output = "Surgical Service: #{@name} #{@id}\n"
      output += "============================================================\n\n"
      output << "Type: #{@type == :major ? 'Major Surgery' : 'Minor Surgery'}\n"
      output << "Price: #{@price} euros\n\n"
      
      output << "Equipment:\n"
      if @equipment.empty?
        output << "- None\n"
      else
        @equipment.each { |k, v| output << "- #{k}: #{v}\n" }
      end
      output << "\n"
      
      output << "Rooms:\n"
      if @operating_room_list.empty?
        output << "- None\n"
      else
        @operating_room_list.each do |q|
          output << "- Operating room: #{q.name}, status: #{q.status}, type: #{q.type}"
          output << ", equipment: (#{q.equipment.map(&:name).join(', ')})" if q.equipment.any?
          output << "\n"
        end
      end
      output << "\n"
      
      output << "Staff:\n"
      if @staff_list.empty?
        output << "- None\n"
      else
        type_mapping = {
          Healthcare::Anesthesiologist => "Anesthesiologist",
          Healthcare::Assistant => "Assistant",
          Healthcare::Surgeon => "Surgeon",
          Healthcare::Other => "Other"
        }
        
        @staff_list.each do |p|
          type = type_mapping[p.class]
          output << "- #{type}: #{p.name}, shift: #{p.shift}"
          output << ", specialty: #{p.specialty}" if p.respond_to?(:specialty)
          output << "\n"
        end
      end
      
      output
    end

    private

    # Validates a value against the predefined validations.
    #
    # @param type [Symbol] Type of validation to apply
    # @param value [Object] Value to validate
    # @raise [ArgumentError] If the value does not pass the validation
    def validate(type, value)
      raise ArgumentError, "#{type} is not valid: #{value}" unless VALIDATIONS[type]&.call(value)
    end
  end
end