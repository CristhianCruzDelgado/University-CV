# frozen_string_literal: true

require_relative "healthcare/staff"
require_relative "healthcare/anesthesiologist"
require_relative "healthcare/assistant"
require_relative "healthcare/surgeon"
require_relative "healthcare/other"
require_relative "healthcare/operating_room"
require_relative "healthcare/biosafety"
require_relative "healthcare/functional"
require_relative "healthcare/surgical_service"
require_relative "healthcare/major_surgery"
require_relative "healthcare/minor_surgery"
require_relative "healthcare/surgical_dsl"
require_relative "healthcare/utilities"
require_relative "healthcare/constants"
require_relative "healthcare/version"

# Main module of the healthcare system.
# It holds classes, constants and errors related to healthcare services.
module Healthcare
  # Base error for the exceptions of the Healthcare module.
  #
  # @example Raise a custom error
  #   raise Healthcare::Error, "A problem occurred"
  class Error < StandardError; end

  # Returns the total number of operating rooms of an array of surgical services.
  #
  # @param services [Array<SurgicalService>] Array of surgical service objects
  # @return [Integer] Total sum of the operating rooms of every service
  # @raise [TypeError] if services is not an Array
  def self.total_operating_room_count(services)
    raise TypeError, "services is not an Array" unless Array === services
    count = 0
    i = 0
    while services[i]
      count += services[i].operating_room_count 
      i += 1
    end
    count
  end

  # Returns the total number of staff of an array of surgical services.
  #
  # @param services [Array<SurgicalService>] Array of surgical service objects
  # @return [Integer] Total sum of the staff of every service
  # @raise [TypeError] if services is not an Array
  def self.total_staff_count(services)
    raise TypeError, "services is not an Array" unless Array === services
    count = 0
    i = 0
    while services[i]
      count += services[i].staff_count
      i += 1
    end
    count
  end

  # Merges two surgical services
  #
  # @param service1 [SurgicalService] First service to merge
  # @param service2 [SurgicalService] Second service to merge
  # @return [SurgicalService] New merged service
  # @raise [TypeError] if any of the parameters is not a SurgicalService
	def self.merge_services(service1, service2)
		raise TypeError, "some service is not a SurgicalService" unless SurgicalService === service1 && SurgicalService === service2
		service1 + service2
	end
end
