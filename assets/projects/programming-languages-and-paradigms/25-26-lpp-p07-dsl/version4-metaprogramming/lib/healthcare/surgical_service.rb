# frozen_string_literal: true

module Healthcare
  # Represents a surgical service within a healthcare facility.
  # Includes information about its operating rooms and staff.
  #
  # @since 1.0.0
  class SurgicalService
    include Comparable
    
    # @return [Integer] Unique identifier of the service.
    attr_reader :id

    # @return [String] Name of the surgical service.
    attr_reader :name

    # @return [Array] List of available operating rooms.
    attr_reader :operating_rooms

    # @return [Array] Staff assigned to the service.
    attr_reader :staff

    # @return [Integer] Price of the surgical service.
    attr_reader :price

    # Initializes a new instance of {SurgicalService}.
    #
    # @param id [Integer] Identifier of the service.
    # @param name [String] Name of the service.
    # @param operating_rooms [Array] Operating rooms of the service.
    # @param staff [Array] Assigned staff.
    # @param price [Integer] Price of the service.
    # @raise [TypeError] if any parameter does not have the expected type
    def initialize(id, name, operating_rooms = [], staff = [], price = 1.0)
      raise TypeError, "id is not an Integer" unless Integer === id
      raise TypeError, "name is not a String" unless String === name
      raise TypeError, "operating rooms is not an Array" unless Array === operating_rooms
      raise TypeError, "staff is not an Array" unless Array === staff
      raise TypeError, "price is not a Float" unless Float === price
      @id = id
      @name = name
      @operating_rooms = operating_rooms
      @staff = staff
      @price = price
    end

    # Method that must return a string representation of the object.
    #
    # @abstract This method must be implemented in the subclass.
    # @return [String] Name of the surgical service
    def to_s
      "#{@name}"
    end

    # Computes the total number of operating rooms registered in the service.
    #
    # The method walks the internal `@operating_rooms` array without using
    # Array helper methods, counting each valid element by hand.
    #
    # @return [Integer] The number of available operating rooms.
    def operating_room_count
      count = 0
      i = 0
      while @operating_rooms[i]
        count += 1
        i += 1
      end
      count
    end

    # Gets a list with the status of each operating room.
    #
    # The method walks the `@operating_rooms` array by hand and takes the value
    # of the `status` attribute of each operating room, storing it in a new array.
    #
    # @return [Array<String>] An array with the status of each operating room.
    def operating_room_statuses
      status = []
      i = 0
      while @operating_rooms[i]
        status[i] = @operating_rooms[i].status
        i += 1
      end
      status        
    end

    # Computes the total number of assigned staff members.
    #
    # This method walks the `@staff` array by hand without using
    # built-in Array methods to count the elements.
    #
    # @return [Integer] The number of available staff.
    def staff_count
      count = 0
      i = 0
      while @staff[i]
        count += 1
        i += 1
      end
      count
    end

    # Computes how many staff members belong to a given shift.
    #
    # The method walks the `@staff` array and adds one for each element whose
    # `shift` attribute matches the given value.
    #
    # @param shift [String, Symbol, Integer] Value that identifies the shift
    #   (for example: :morning, :afternoon, :night).
    #
    # @return [Integer] The number of workers assigned to the given shift.
    def shift_staff_count(shift)
      count = 0
      i = 0
      while @staff[i]
        if @staff[i].shift == shift
          count += 1
        end
        i += 1
      end
      count
    end

    # Compares this instance with another one by price.
    #
    # This method implements the `<=>` operator so that the class can
    # include `Comparable`. The comparison is based on the `price` attribute.
    #
    # @param other [Object] Another object with a `price` method that can be compared
    # @return [Integer, nil]
    #   -1 if self.price < other.price
    #    0 if self.price == other.price
    #    1 if self.price > other.price
    #    nil if other has no compatible `price` method
    def <=>(other)
      return nil unless other.respond_to?(:price)
      price <=> other.price
    end

    # Overload of the + operator
    #
    # @param other [SurgicalService] Another service
    # @return [SurgicalService] Merge of both services
    def +(other)
      return nil unless other.is_a?(SurgicalService)
      id = @id
      name = @name + " and " + other.name
      operating_rooms = @operating_rooms + other.operating_rooms
      staff = @staff + other.staff
      price = @price + other.price  
      SurgicalService.new(id, name, operating_rooms, staff, price)
    end

    # Computes the ratio of staff per operating room.
    #
    # @return [Float] Ratio of staff per operating room.
    def staff_per_operating_room
      return 0.0 if operating_room_count.zero?
      staff_count.to_f / operating_room_count
    end

    # Computes the ratio of price per operating room.
    #
    # @return [Float] Ratio of price per operating room.
    def price_per_operating_room
      return 0.0 if operating_room_count.zero?
      price.to_f / operating_room_count
    end

    # Computes the ratio of price per staff member.
    #
    # @return [Float] Ratio of price per staff member.
    def price_per_staff
      return 0.0 if staff_count.zero?
      price.to_f / staff_count
    end
  end
end