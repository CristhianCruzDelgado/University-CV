# frozen_string_literal: true

module Healthcare
  class OperatingRoom

    @@operating_room_count = 0

    attr_reader :id, :status, :equipment

    def initialize(id, status, equipment)
      @@operating_room_count += 1
      @id = id
      @status = status
      @equipment = equipment
    end

    def to_s
      ""
    end

    def self.operating_room_count
      @@operating_room_count
    end
  end
end