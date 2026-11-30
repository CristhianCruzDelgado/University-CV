# frozen_string_literal: true

module Healthcare
  class Surgeon < Staff
    def initialize(id, name, shift)
      super(id, name, shift)
    end

    def to_s
      ""
    end
  end
end