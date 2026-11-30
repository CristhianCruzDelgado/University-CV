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

    # @return [String] Current status of the operating room (for example "Available", "Occupied").
    attr_reader :status

    # @return [Array] Equipment available in the operating room.
    attr_reader :equipment

    # Initializes a new instance of {OperatingRoom}.
    #
    # @param id [Integer] Identifier of the operating room.
    # @param status [String] Status of the operating room.
    # @param equipment [Array] List of the available equipment.
    #
    # @example Create a new operating room
    #   Healthcare::OperatingRoom.new(1, "Available", ["ECG", "Ventilator"])
    def initialize(id, status, equipment)
      @@operating_room_count += 1
      @id = id
      @status = status
      @equipment = equipment
    end

    # String representation of the operating room.
    #
    # @return [String] Descriptive string of the operating room.
    def to_s
      ""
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
      id <=> other.id
    end
  end
end