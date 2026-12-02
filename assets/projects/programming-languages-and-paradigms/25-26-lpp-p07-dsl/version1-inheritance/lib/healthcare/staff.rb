# frozen_string_literal: true

module Healthcare
  class Staff

    @@staff_count = 0

    attr_reader :id, :name, :shift

    def initialize(id, name, shift)
      @@staff_count += 1
      @id = id
      @name = name
      @shift = shift
    end

    def to_s
      ""
    end

    def self.staff_count
      @@staff_count
    end
  end
end