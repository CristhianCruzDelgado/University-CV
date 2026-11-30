# frozen_string_literal: true

module Healthcare
  class Anesthesiologist < Staff
    attr_reader :anesthesia

    def initialize(id, name, shift, anesthesia)
      super(id, name, shift)
      @anesthesia = anesthesia
    end

    def to_s
      ""
    end
  end
end