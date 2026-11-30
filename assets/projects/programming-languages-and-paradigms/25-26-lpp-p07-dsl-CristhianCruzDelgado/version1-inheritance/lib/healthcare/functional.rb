# frozen_string_literal: true

module Healthcare
  class Functional < OperatingRoom
    attr_reader :invasiveness, :anesthesia

    def initialize(id, status, equipment, invasiveness, anesthesia)
      super(id, status, equipment)
      @invasiveness = invasiveness
      @anesthesia = anesthesia
    end

    def to_s
      ""
    end
  end
end