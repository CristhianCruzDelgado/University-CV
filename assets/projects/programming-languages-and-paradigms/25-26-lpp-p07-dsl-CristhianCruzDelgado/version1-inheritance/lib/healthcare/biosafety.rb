# frozen_string_literal: true

module Healthcare
  class Biosafety < OperatingRoom
    attr_reader :cleanliness, :sterility

    def initialize(id, status, equipment, cleanliness, sterility)
      super(id, status, equipment)
      @cleanliness = cleanliness
      @sterility = sterility
    end

    def to_s
      ""
    end
  end
end