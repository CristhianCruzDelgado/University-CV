# frozen_string_literal: true

module Healthcare
  class Other < Staff
    attr_reader :specialty

    SPECIALTIES = ["circulating nurse", "resident", "student"]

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