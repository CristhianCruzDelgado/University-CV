# frozen_string_literal: true

require_relative "healthcare/constants"
require_relative "healthcare/staff"
require_relative "healthcare/anesthesiologist"
require_relative "healthcare/assistant"
require_relative "healthcare/surgeon"
require_relative "healthcare/other"
require_relative "healthcare/operating_room"
require_relative "healthcare/biosafety"
require_relative "healthcare/functional"
require_relative "healthcare/surgical_service"
require_relative "healthcare/version"

module Healthcare
  class Error < StandardError; end
  # Your code goes here...
end
