# frozen_string_literal: true

module Healthcare
  class Assistant < Staff
    attr_reader :specialty

    SPECIALTIES = ["first surgical assistant", "surgical technologist", "nurse anesthetist"]

    def initialize(id, name, shift, specialty)
      unless SPECIALTIES.include?(specialty)
        raise ArgumentError, "Invalid specialty: #{specialty}"
      end
      super(id, name, shift)
      @specialty = specialty
    end

    def to_s
      ""
    end
  end
end