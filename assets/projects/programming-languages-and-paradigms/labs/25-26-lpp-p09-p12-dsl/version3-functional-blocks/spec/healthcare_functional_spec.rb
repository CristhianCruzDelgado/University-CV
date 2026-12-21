# frozen_string_literal: true

RSpec.describe Healthcare do

  # 
  # Test variables
  #

  surgical_service_1 = Healthcare::SurgicalService.new(1, "surgical service 1", [], [], 100)
  major_surgery_1 = Healthcare::MajorSurgery.new(1, "major surgery 1", [], [], 100, 1, 1, 1, 1)
  minor_surgery_1 = Healthcare::MinorSurgery.new(1, "minor surgery 1", [], [], 100, 1, 1)
  operating_room_1 = Healthcare::OperatingRoom.new(1, "operating room 1", "free", [])
  functional_1 = Healthcare::Functional.new(1, "functional 1", "free", [], "Grade A")
  biosafety_1 = Healthcare::Biosafety.new(1, "functional 1", "free", [], "ISO 5")
  staff_1 = Healthcare::Staff.new(1, "staff 1", "morning")
  anesthesiologist_1 = Healthcare::Anesthesiologist.new(1, "anesthesiologist 1", "morning")
  assistant_1 = Healthcare::Assistant.new(1, "assistant 1", "morning", "first surgical assistant")
  surgeon_1 = Healthcare::Surgeon.new(1, "surgeon 1", "morning")
  other_1 = Healthcare::Other.new(1, "other 1", "morning", "circulating nurse")

  #
  # Pruebas of inheritance
  #

  it "Object instance tests" do
    expect(surgical_service_1).to be_instance_of(Healthcare::SurgicalService)
    expect(major_surgery_1).to be_instance_of(Healthcare::MajorSurgery)
    expect(minor_surgery_1).to be_instance_of(Healthcare::MinorSurgery)
    expect(operating_room_1).to be_instance_of(Healthcare::OperatingRoom)
    expect(biosafety_1).to be_instance_of(Healthcare::Biosafety)
    expect(functional_1).to be_instance_of(Healthcare::Functional)
    expect(staff_1).to be_instance_of(Healthcare::Staff)
    expect(anesthesiologist_1).to be_instance_of(Healthcare::Anesthesiologist)
    expect(assistant_1).to be_instance_of(Healthcare::Assistant)
    expect(surgeon_1).to be_instance_of(Healthcare::Surgeon)
    expect(other_1).to be_instance_of(Healthcare::Other)
  end

  it "Class inheritance tests" do
    expect(Healthcare::SurgicalService).to be_a(Class)
    expect(Healthcare::MajorSurgery).to be_a(Class)
    expect(Healthcare::MinorSurgery).to be_a(Class)
    expect(Healthcare::OperatingRoom).to be_a(Class)
    expect(Healthcare::Biosafety).to be_a(Class)
    expect(Healthcare::Functional).to be_a(Class)
    expect(Healthcare::Staff).to be_a(Class)
    expect(Healthcare::Anesthesiologist).to be_a(Class)
    expect(Healthcare::Assistant).to be_a(Class)
    expect(Healthcare::Surgeon).to be_a(Class)
    expect(Healthcare::Other).to be_a(Class)

    expect(Class).to be_a(Module)
    expect(Module).to be_a(Object)
    expect(Object).to be_a(BasicObject) 
  end 

  it "Inheritance hierarchy tests" do
    expect(Healthcare::MajorSurgery.superclass).to eq(Healthcare::SurgicalService)
    expect(Healthcare::MinorSurgery.superclass).to eq(Healthcare::SurgicalService)
    expect(Healthcare::Functional.superclass).to eq(Healthcare::OperatingRoom)
    expect(Healthcare::Biosafety.superclass).to eq(Healthcare::OperatingRoom)
    expect(Healthcare::Anesthesiologist.superclass).to eq(Healthcare::Staff)
    expect(Healthcare::Assistant.superclass).to eq(Healthcare::Staff)
    expect(Healthcare::Surgeon.superclass).to eq(Healthcare::Staff)
    expect(Healthcare::Other.superclass).to eq(Healthcare::Staff)

    expect(Healthcare::SurgicalService.superclass).to eq(Object)
    expect(Healthcare::OperatingRoom.superclass).to eq(Object)
    expect(Healthcare::Staff.superclass).to eq(Object)

    expect(Object.superclass).to eq(BasicObject)
  end

  it "Object instance inheritance tests" do
    expect(major_surgery_1).to be_a(Healthcare::SurgicalService)
    expect(minor_surgery_1).to be_a(Healthcare::SurgicalService)
    expect(functional_1).to be_a(Healthcare::OperatingRoom)
    expect(biosafety_1).to be_a(Healthcare::OperatingRoom)
    expect(anesthesiologist_1).to be_a(Healthcare::Staff)
    expect(assistant_1).to be_a(Healthcare::Staff)
    expect(surgeon_1).to be_a(Healthcare::Staff)
    expect(other_1).to be_a(Healthcare::Staff)
  end

  it "Inherited instance method tests" do
    expect(major_surgery_1).to respond_to(:id)
    expect(major_surgery_1).to respond_to(:name)
    expect(major_surgery_1).to respond_to(:operating_rooms)
    expect(major_surgery_1).to respond_to(:staff)
    expect(major_surgery_1).to respond_to(:price)
    expect(minor_surgery_1).to respond_to(:id)
    expect(minor_surgery_1).to respond_to(:name)
    expect(minor_surgery_1).to respond_to(:operating_rooms)
    expect(minor_surgery_1).to respond_to(:staff)
    expect(minor_surgery_1).to respond_to(:price)
    expect(biosafety_1).to respond_to(:id)
    expect(biosafety_1).to respond_to(:name)
    expect(functional_1).to respond_to(:id)
    expect(functional_1).to respond_to(:name)
    expect(anesthesiologist_1).to respond_to(:id)
    expect(anesthesiologist_1).to respond_to(:name)
    expect(assistant_1).to respond_to(:id)
    expect(assistant_1).to respond_to(:name)
    expect(surgeon_1).to respond_to(:id)
    expect(surgeon_1).to respond_to(:name)
    expect(other_1).to respond_to(:id)
    expect(other_1).to respond_to(:name)
  end

  #
  # Polymorphism tests
  #

  it "Polymorphism tests" do
    expect(Healthcare::SurgicalService).to include(Comparable)
    expect(Healthcare::MajorSurgery).to include(Comparable)
    expect(Healthcare::MinorSurgery).to include(Comparable)
    expect(Healthcare::OperatingRoom).to include(Comparable)
    expect(Healthcare::Biosafety).to include(Comparable)
    expect(Healthcare::Functional).to include(Comparable)
    expect(Healthcare::Staff).to include(Comparable)
    expect(Healthcare::Anesthesiologist).to include(Comparable)
    expect(Healthcare::Assistant).to include(Comparable)
    expect(Healthcare::Surgeon).to include(Comparable)
    expect(Healthcare::Other).to include(Comparable)

    expect(Comparable).to be_a(Module)
  end


  #
  # Test variables for the indicators
  #

  surgical_service_2 = Healthcare::SurgicalService.new(2, "surgical service 2", [operating_room_1, biosafety_1, functional_1], 
  [anesthesiologist_1, assistant_1, surgeon_1, other_1], 100)
  major_surgery_2 = Healthcare::MajorSurgery.new(2, "major surgery 2", [operating_room_1, biosafety_1, functional_1],
  [anesthesiologist_1, assistant_1, surgeon_1, other_1], 100, 1, 1, 1, 1)
  minor_surgery_2 = Healthcare::MinorSurgery.new(2, "minor surgery 2", [operating_room_1, biosafety_1, functional_1],
  [anesthesiologist_1, assistant_1, surgeon_1, other_1], 100, 1, 1)

  #
  # Staff availability per operating room tests
  #

  it "Staff availability per operating room tests" do
    expect(surgical_service_1).to respond_to(:staff_per_operating_room)
    expect(major_surgery_1).to respond_to(:staff_per_operating_room)
    expect(minor_surgery_1).to respond_to(:staff_per_operating_room)

    expect(surgical_service_1.staff_per_operating_room).to eq(0)
    expect(major_surgery_1.staff_per_operating_room).to eq(0)
    expect(minor_surgery_1.staff_per_operating_room).to eq(0)

    expect(surgical_service_2.staff_per_operating_room).to eq(4.0/3)
    expect(major_surgery_2.staff_per_operating_room).to eq(4.0/3)
    expect(minor_surgery_2.staff_per_operating_room).to eq(4.0/3)
  end

  #
  # Relative cost per operating room tests
  #

  it "Relative cost per operating room tests" do
    expect(surgical_service_1).to respond_to(:price_per_operating_room)
    expect(major_surgery_1).to respond_to(:price_per_operating_room)
    expect(minor_surgery_1).to respond_to(:price_per_operating_room)

    expect(surgical_service_1.price_per_operating_room).to eq(0)
    expect(major_surgery_1.price_per_operating_room).to eq(0)
    expect(minor_surgery_1.price_per_operating_room).to eq(0)

    expect(surgical_service_2.price_per_operating_room).to eq(100.0/3)
    expect(major_surgery_2.price_per_operating_room).to eq(100.0/3)
    expect(minor_surgery_2.price_per_operating_room).to eq(100.0/3)
  end

  #
  # Relative cost per staff member tests
  #

  it "Relative cost per staff member tests" do
    expect(surgical_service_1).to respond_to(:price_per_staff)
    expect(major_surgery_1).to respond_to(:price_per_staff)
    expect(minor_surgery_1).to respond_to(:price_per_staff)

    expect(surgical_service_1.price_per_staff).to eq(0)
    expect(major_surgery_1.price_per_staff).to eq(0)
    expect(minor_surgery_1.price_per_staff).to eq(0)

    expect(surgical_service_2.price_per_staff).to eq(25.0)
    expect(major_surgery_2.price_per_staff).to eq(25.0)
    expect(minor_surgery_2.price_per_staff).to eq(25.0)
  end

  #
  # Utilities module tests
  #

  it "Utilities module tests" do
    expect(Healthcare).to be_a(Module)
    expect(Healthcare::Utilities).to be_a(Module)
  end

  #
  # Test variables for the utilities
  #

  data_1 = [1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0]
  data_2 = []
  data_3 = [-1.0, -2.0, -3.0, -4.0, -5.0, -6.0, -7.0, -8.0, -9.0]

  data_1_dup = data_1.dup
  data_2_dup = data_2.dup
  data_3_dup = data_3.dup

  it "Tests for computing the mean" do
    expect(Healthcare::Utilities).to respond_to(:calculate_mean)
    expect(Healthcare::Utilities::calculate_mean.call(data_1)).to eq(5.0)
    expect(Healthcare::Utilities::calculate_mean.call(data_2)).to eq(nil)
    expect(Healthcare::Utilities::calculate_mean.call(data_3)).to eq(-5.0)
  end

  it "Tests for computing the median" do
    expect(Healthcare::Utilities).to respond_to(:calculate_median)
    expect(Healthcare::Utilities::calculate_median.call(data_1)).to eq(5.0)
    expect(Healthcare::Utilities::calculate_median.call(data_2)).to eq(nil)
    expect(Healthcare::Utilities::calculate_median.call(data_3)).to eq(-5.0)
  end

  it "Tests for computing the mode" do
    expect(Healthcare::Utilities).to respond_to(:calculate_mode)
    expect(Healthcare::Utilities::calculate_mode.call(data_1)).to eq(1.0)
    expect(Healthcare::Utilities::calculate_mode.call(data_2)).to eq(nil)
    expect(Healthcare::Utilities::calculate_mode.call(data_3)).to eq(-1.0)
  end

  it "Tests for computing the maximum" do
    expect(Healthcare::Utilities).to respond_to(:calculate_maximum)
    expect(Healthcare::Utilities::calculate_maximum.call(data_1)).to eq(9.0)
    expect(Healthcare::Utilities::calculate_maximum.call(data_2)).to eq(nil)
    expect(Healthcare::Utilities::calculate_maximum.call(data_3)).to eq(-1.0)
  end

  it "Tests for computing the minimum" do
    expect(Healthcare::Utilities).to respond_to(:calculate_minimum)
    expect(Healthcare::Utilities::calculate_minimum.call(data_1)).to eq(1.0)
    expect(Healthcare::Utilities::calculate_minimum.call(data_2)).to eq(nil)
    expect(Healthcare::Utilities::calculate_minimum.call(data_3)).to eq(-9.0)
  end

  it "Tests for computing the standard deviation" do
    expect(Healthcare::Utilities).to respond_to(:calculate_deviation)
    expect(Healthcare::Utilities::calculate_deviation.call(data_1)).to be_within(0.0001).of(2.581988897471611)
    expect(Healthcare::Utilities::calculate_deviation.call(data_2)).to eq(nil)
    expect(Healthcare::Utilities::calculate_deviation.call(data_3)).to be_within(0.0001).of(2.581988897471611)
  end

  #
  # Pure function tests
  #

  it "Pure function tests 1" do
    expect(data_1).to eq(data_1_dup)

    Healthcare::Utilities.calculate_mean.call(data_1)
    Healthcare::Utilities.calculate_median.call(data_1)
    Healthcare::Utilities.calculate_mode.call(data_1)
    Healthcare::Utilities.calculate_maximum.call(data_1)
    Healthcare::Utilities.calculate_minimum.call(data_1)
    Healthcare::Utilities.calculate_deviation.call(data_1)

    expect(data_1).to eq(data_1_dup)
  end

  # 
  # Test variables for the pure functions
  #

  mean_1 = Healthcare::Utilities.calculate_mean.call(data_1)
  mean_1_dup = Healthcare::Utilities.calculate_mean.call(data_1_dup)
  median_1 = Healthcare::Utilities.calculate_median.call(data_1)
  median_1_dup = Healthcare::Utilities.calculate_median.call(data_1_dup)
  mode_1 = Healthcare::Utilities.calculate_mode.call(data_1)
  mode_1_dup = Healthcare::Utilities.calculate_mode.call(data_1_dup)
  maximum_1 = Healthcare::Utilities.calculate_maximum.call(data_1)
  maximum_1_dup = Healthcare::Utilities.calculate_maximum.call(data_1_dup)
  minimum_1 = Healthcare::Utilities.calculate_minimum.call(data_1)
  minimum_1_dup = Healthcare::Utilities.calculate_minimum.call(data_1_dup)
  deviation_1 = Healthcare::Utilities.calculate_deviation.call(data_1)
  deviation_1_dup = Healthcare::Utilities.calculate_deviation.call(data_1_dup)

  it "Pure function tests 2" do
    expect(mean_1).to eq(mean_1_dup)
    expect(median_1).to eq(median_1_dup)
    expect(mode_1).to eq(mode_1_dup)
    expect(maximum_1).to eq(maximum_1_dup)
    expect(minimum_1).to eq(minimum_1_dup)
    expect(deviation_1).to eq(deviation_1_dup)
  end

  it "Enumerable method tests" do 
    expect([].respond_to?(:sum)).to be(true)
    expect([].respond_to?(:tally)).to be(true)
    expect([].respond_to?(:max_by)).to be(true)
    expect([].respond_to?(:max)).to be(true)
    expect([].respond_to?(:min)).to be(true)
    expect([].respond_to?(:reduce)).to be(true)
    
    expect(Array).to include(Enumerable)
    expect(Enumerable).to be_a(Module)
  end

  #
  # Tests of closures that capture context
  #

  it "Tests of closures that capture context 1" do
    expect(Healthcare::Utilities::calculate_mean).to be_a(Proc)
    expect(Healthcare::Utilities::calculate_mode).to be_a(Proc)
    expect(Healthcare::Utilities::calculate_maximum).to be_a(Proc)
    expect(Healthcare::Utilities::calculate_minimum).to be_a(Proc)
    expect(Healthcare::Utilities::calculate_deviation).to be_a(Proc)

    expect(Proc).to be_a(Class)
  end

  it "Tests of closures that capture context 2" do
    expect(Healthcare::Utilities::calculate_mean.lambda?).to eq(true)
    expect(Healthcare::Utilities::calculate_mode.lambda?).to eq(true)
    expect(Healthcare::Utilities::calculate_maximum.lambda?).to eq(true)
    expect(Healthcare::Utilities::calculate_minimum.lambda?).to eq(true)
    expect(Healthcare::Utilities::calculate_deviation.lambda?).to eq(true)
  end

  it "Tests of closures that capture context 3" do
    expect(Healthcare::Utilities::calculate_mean).to be_instance_of(Proc)
    expect(Healthcare::Utilities::calculate_mode).to be_instance_of(Proc)
    expect(Healthcare::Utilities::calculate_maximum).to be_instance_of(Proc)
    expect(Healthcare::Utilities::calculate_minimum).to be_instance_of(Proc)
    expect(Healthcare::Utilities::calculate_deviation).to be_instance_of(Proc)
  end

  #
  # Function composition tests
  #

  it "Function composition tests" do
    expect(Healthcare::Utilities).to respond_to(:compose_statistic)
    expect(Healthcare::Utilities::compose_statistic(Healthcare::Utilities::calculate_mean)).to be_a(Proc)
    expect(Healthcare::Utilities::compose_statistic(Healthcare::Utilities::calculate_mode)).to be_a(Proc)
    expect(Healthcare::Utilities::compose_statistic(Healthcare::Utilities::calculate_maximum)).to be_a(Proc)
    expect(Healthcare::Utilities::compose_statistic(Healthcare::Utilities::calculate_minimum)).to be_a(Proc)
    expect(Healthcare::Utilities::compose_statistic(Healthcare::Utilities::calculate_deviation)).to be_a(Proc)
  end

  #
  # Tests of blocks as predicates
  # Tests of how the code works
  #

  it "Mean tests" do
    expect(Healthcare::Utilities).to respond_to(:mean)
    expect(Healthcare::Utilities.mean(data_1) { |x| x > 0 }).to eq(5.0)
    expect(Healthcare::Utilities.mean(data_1) {}).to eq(nil)
    expect(Healthcare::Utilities.mean(data_1) { |x| x < 0 }).to eq(nil)
  end

  it "Median tests" do
    expect(Healthcare::Utilities).to respond_to(:median)
    expect(Healthcare::Utilities.median(data_1) { |x| x > 0 }).to eq(5.0)
    expect(Healthcare::Utilities.median(data_1) {}).to eq(nil)
    expect(Healthcare::Utilities.median(data_1) { |x| x < 0 }).to eq(nil)
  end

  it "Mode tests" do
    expect(Healthcare::Utilities).to respond_to(:mode)
    expect(Healthcare::Utilities.mode(data_1) { |x| x > 0 }).to eq(1.0)
    expect(Healthcare::Utilities.mode(data_1) {}).to eq(nil)
    expect(Healthcare::Utilities.mode(data_1) { |x| x < 0 }).to eq(nil)
  end

  it "Maximum tests" do
    expect(Healthcare::Utilities).to respond_to(:maximum)
    expect(Healthcare::Utilities.maximum(data_1) { |x| x > 0 }).to eq(9.0)
    expect(Healthcare::Utilities.maximum(data_1) {}).to eq(nil)
    expect(Healthcare::Utilities.maximum(data_1) { |x| x < 0 }).to eq(nil)
  end

  it "Minimum tests" do
    expect(Healthcare::Utilities).to respond_to(:minimum)
    expect(Healthcare::Utilities.minimum(data_1) { |x| x > 0 }).to eq(1.0)
    expect(Healthcare::Utilities.minimum(data_1) {}).to eq(nil)
    expect(Healthcare::Utilities.minimum(data_1) { |x| x < 0 }).to eq(nil)
  end

  it "Standard deviation tests" do
    expect(Healthcare::Utilities).to respond_to(:standard_deviation)
    expect(Healthcare::Utilities.standard_deviation(data_1) { |x| x > 0 }).to be_within(0.0001).of(2.58199)
    expect(Healthcare::Utilities.standard_deviation(data_1) {}).to eq(nil)
    expect(Healthcare::Utilities.standard_deviation(data_1) { |x| x < 0 }).to eq(nil)
  end

  #
  # Utilities tests on surgical service indicators
  #

  #
  # Test variables for the utilities with indicators
  #

  sq1_ind1 = surgical_service_1.staff_per_operating_room
  sq1_ind2 = surgical_service_1.price_per_operating_room
  sq1_ind3 = surgical_service_1.price_per_staff

  surgical_service_indicators = [sq1_ind1, sq1_ind2, sq1_ind3]

  sq2_ind1 = surgical_service_2.staff_per_operating_room
  sq2_ind2 = surgical_service_2.price_per_operating_room
  sq2_ind3 = surgical_service_2.price_per_staff

  surgical_service_set_indicators = [sq1_ind1, sq1_ind2, sq1_ind3,
                                               sq2_ind1, sq2_ind2, sq2_ind3]

  it "Mean tests on surgical service indicators" do
    expect(Healthcare::Utilities.mean(surgical_service_indicators)).to eq((sq1_ind1 + sq1_ind2 + sq1_ind3)/3.0)
    expect(Healthcare::Utilities.mean(surgical_service_set_indicators)).to eq((sq1_ind1 + sq1_ind2 + sq1_ind3 + sq2_ind1 + sq2_ind2 + sq2_ind3)/6.0)
  end

  it "Median tests on surgical service indicators" do
    expect(Healthcare::Utilities.median(surgical_service_indicators)).to eq(sq1_ind2)
    expect(Healthcare::Utilities.median(surgical_service_set_indicators)).to eq(sq1_ind3 + sq2_ind1 / 2.0)
  end

  it "Mode tests on surgical service indicators" do
    expect(Healthcare::Utilities.mode(surgical_service_indicators)).to eq(sq1_ind1)
    expect(Healthcare::Utilities.mode(surgical_service_set_indicators)).to eq(sq1_ind1)
  end

  it "Maximum tests on surgical service indicators" do
    expect(Healthcare::Utilities.maximum(surgical_service_indicators)).to eq(sq1_ind1)
    expect(Healthcare::Utilities.maximum(surgical_service_set_indicators)).to eq(sq2_ind2)
  end

  it "Minimum tests on surgical service indicators" do
    expect(Healthcare::Utilities.minimum(surgical_service_indicators)).to eq(sq1_ind1)
    expect(Healthcare::Utilities.minimum(surgical_service_set_indicators)).to eq(sq1_ind1)
  end

  it "Standard deviation tests on surgical service indicators" do
    expect(Healthcare::Utilities.standard_deviation(surgical_service_indicators)).to eq(0.0)
    expect(Healthcare::Utilities.standard_deviation(surgical_service_set_indicators)).to be_within(0.0001).of(13.81145)
  end
end