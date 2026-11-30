# frozen_string_literal: true

module Healthcare
  class SurgicalService
    attr_reader :id, :name, :operating_rooms, :staff

    def initialize(id, name, operating_rooms, staff)
      @id = id
      @name = name
      @operating_rooms = operating_rooms
      @staff = staff
    end

    def to_s
      ""
    end
  end
end