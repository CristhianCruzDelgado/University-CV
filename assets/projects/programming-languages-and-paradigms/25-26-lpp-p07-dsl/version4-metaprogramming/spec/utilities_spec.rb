# frozen_string_literal: true

RSpec.describe Healthcare do
  describe "Utilities" do

    it "module Utilities has the correct type" do
      expect(Healthcare::Utilities).to be_a(Module)
    end

    it "class Proc has the correct type" do
      expect(Proc).to be_a(Class)
    end

    it "class Proc is a subclass of Object" do
      expect(Proc.superclass).to eq(Object)
    end

    # descriptive statistics tests

    data_1 = [1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0]
    data_2 = []
    data_3 = [-1.0, -2.0, -3.0, -4.0, -5.0, -6.0, -7.0, -8.0, -9.0]

    data_1_dup = data_1.dup
    data_2_dup = data_2.dup
    data_3_dup = data_3.dup

    it "calculate_mean of Utilities responds correctly" do
      expect(Healthcare::Utilities).to respond_to(:calculate_mean)
    end  

    it "calculate_mean of Utilities has the correct type" do
      expect(Healthcare::Utilities.calculate_mean).to be_a(Proc)
    end

    it "Proc instance responds correctly" do 
      expect(Healthcare::Utilities.calculate_mean).to respond_to(:call)
    end

    it "calculate_mean of Utilities correct values" do
      expect(Healthcare::Utilities::calculate_mean.call(data_1)).to eq(5.0)
      expect(Healthcare::Utilities::calculate_mean.call(data_2)).to eq(nil)
      expect(Healthcare::Utilities::calculate_mean.call(data_3)).to eq(-5.0)
    end

    it "calculate_median of Utilities responds correctly" do
      expect(Healthcare::Utilities).to respond_to(:calculate_median)
    end  

    it "calculate_median of Utilities has the correct type" do
      expect(Healthcare::Utilities.calculate_median).to be_a(Proc)
    end

    it "Proc instance responds correctly" do 
      expect(Healthcare::Utilities.calculate_median).to respond_to(:call)
    end

    it "calcula_median of Utilities correct values" do
      expect(Healthcare::Utilities).to respond_to(:calculate_median)
      expect(Healthcare::Utilities::calculate_median.call(data_1)).to eq(5.0)
      expect(Healthcare::Utilities::calculate_median.call(data_2)).to eq(nil)
      expect(Healthcare::Utilities::calculate_median.call(data_3)).to eq(-5.0)
    end

    it "calculate_mode of Utilities responds correctly" do
      expect(Healthcare::Utilities).to respond_to(:calculate_mode)
    end  

    it "calculate_mode of Utilities has the correct type" do
      expect(Healthcare::Utilities.calculate_mode).to be_a(Proc)
    end

    it "Proc instance responds correctly" do 
      expect(Healthcare::Utilities.calculate_mode).to respond_to(:call)
    end

    it "calculate_mode of Utilities correct values" do
      expect(Healthcare::Utilities::calculate_mode.call(data_1)).to eq(1.0)
      expect(Healthcare::Utilities::calculate_mode.call(data_2)).to eq(nil)
      expect(Healthcare::Utilities::calculate_mode.call(data_3)).to eq(-1.0)
    end

    it "calculate_maximum of Utilities responds correctly" do
      expect(Healthcare::Utilities).to respond_to(:calculate_maximum)
    end  

    it "calculate_maximum of Utilities has the correct type" do
      expect(Healthcare::Utilities.calculate_maximum).to be_a(Proc)
    end

    it "Proc instance responds correctly" do 
      expect(Healthcare::Utilities.calculate_maximum).to respond_to(:call)
    end

    it "calculate_maximum of Utilities correct values" do
      expect(Healthcare::Utilities::calculate_maximum.call(data_1)).to eq(9.0)
      expect(Healthcare::Utilities::calculate_maximum.call(data_2)).to eq(nil)
      expect(Healthcare::Utilities::calculate_maximum.call(data_3)).to eq(-1.0)
    end

    it "calculate_minimum of Utilities responds correctly" do
      expect(Healthcare::Utilities).to respond_to(:calculate_minimum)
    end

    it "calculate_minimum of Utilities has the correct type" do
      expect(Healthcare::Utilities.calculate_minimum).to be_a(Proc)
    end

    it "Proc instance responds correctly" do 
      expect(Healthcare::Utilities.calculate_minimum).to respond_to(:call)
    end

    it "calculate_minimum of Utilities correct values" do
      expect(Healthcare::Utilities::calculate_minimum.call(data_1)).to eq(1.0)
      expect(Healthcare::Utilities::calculate_minimum.call(data_2)).to eq(nil)
      expect(Healthcare::Utilities::calculate_minimum.call(data_3)).to eq(-9.0)
    end
    
    it "calculate_deviation of Utilities responds correctly" do
      expect(Healthcare::Utilities).to respond_to(:calculate_deviation)
    end

    it "calculate_deviation of Utilities has the correct type" do
      expect(Healthcare::Utilities.calculate_deviation).to be_a(Proc)
    end

    it "Proc instance responds correctly" do 
      expect(Healthcare::Utilities.calculate_deviation).to respond_to(:call)
    end

    it "calculate_deviation of Utilities correct values" do
      expect(Healthcare::Utilities::calculate_deviation.call(data_1)).to be_within(0.0001).of(2.581988897471611)
      expect(Healthcare::Utilities::calculate_deviation.call(data_2)).to eq(nil)
      expect(Healthcare::Utilities::calculate_deviation.call(data_3)).to be_within(0.0001).of(2.581988897471611)
    end

    # tests of blocks as predicates

    it "mean of Utilities responds correctly" do
      expect(Healthcare::Utilities).to respond_to(:mean)
    end

    it "mean of Utilities has the correct type" do
      expect(Healthcare::Utilities.mean(data_1)).to be_a(Float)
    end

    it "mean of Utilities with a block as predicate correct values" do
      expect(Healthcare::Utilities.mean(data_1) { |x| x > 0.0 }).to eq(5.0)
      expect(Healthcare::Utilities.mean(data_1) {}).to eq(nil)
      expect(Healthcare::Utilities.mean(data_1) { |x| x < 0.0 }).to eq(nil)
    end

    it "median of Utilities responds correctly" do
      expect(Healthcare::Utilities).to respond_to(:median)
    end

    it "median of Utilities has the correct type" do
      expect(Healthcare::Utilities.median(data_1)).to be_a(Float)
    end

    it "median of Utilities with a block as predicate correct values" do
      expect(Healthcare::Utilities.median(data_1) { |x| x > 0.0 }).to eq(5.0)
      expect(Healthcare::Utilities.median(data_1) {}).to eq(nil)
      expect(Healthcare::Utilities.median(data_1) { |x| x < 0.0 }).to eq(nil)
    end

    it "mode of Utilities responds correctly" do
      expect(Healthcare::Utilities).to respond_to(:mode)
    end

    it "mode of Utilities has the correct type" do
      expect(Healthcare::Utilities.mode(data_1)).to be_a(Float)
    end

    it "mode of Utilities with a block as predicate correct values" do
      expect(Healthcare::Utilities.mode(data_1) { |x| x > 0.0 }).to eq(1.0)
      expect(Healthcare::Utilities.mode(data_1) {}).to eq(nil)
      expect(Healthcare::Utilities.mode(data_1) { |x| x < 0.0 }).to eq(nil)
    end

    it "maximum of Utilities responds correctly" do
      expect(Healthcare::Utilities).to respond_to(:maximum)
    end

    it "maximum of Utilities has the correct type" do
      expect(Healthcare::Utilities.maximum(data_1)).to be_a(Float)
    end

    it "maximum of Utilities with a block as predicate correct values" do
      expect(Healthcare::Utilities.maximum(data_1) { |x| x > 0.0 }).to eq(9.0)
      expect(Healthcare::Utilities.maximum(data_1) {}).to eq(nil)
      expect(Healthcare::Utilities.maximum(data_1) { |x| x < 0.0 }).to eq(nil)
    end

    it "minimum of Utilities responds correctly" do
      expect(Healthcare::Utilities).to respond_to(:minimum)
    end

    it "minimum of Utilities has the correct type" do
      expect(Healthcare::Utilities.minimum(data_1)).to be_a(Float)
    end

    it "minimum of Utilities with a block as predicate correct values" do
      expect(Healthcare::Utilities.minimum(data_1) { |x| x > 0.0 }).to eq(1.0)
      expect(Healthcare::Utilities.minimum(data_1) {}).to eq(nil)
      expect(Healthcare::Utilities.minimum(data_1) { |x| x < 0.0 }).to eq(nil)
    end

    it "deviation of Utilities responds correctly" do
      expect(Healthcare::Utilities).to respond_to(:deviation)
    end

    it "deviation of Utilities has the correct type" do
      expect(Healthcare::Utilities.deviation(data_1)).to be_a(Float)
    end

    it "deviation of Utilities with a block as predicate correct values" do
      expect(Healthcare::Utilities.deviation(data_1) { |x| x > 0.0 }).to be_within(0.0001).of(2.58199)
      expect(Healthcare::Utilities.deviation(data_1) {}).to eq(nil)
      expect(Healthcare::Utilities.deviation(data_1) { |x| x < 0.0 }).to eq(nil)
    end

    # pure function tests

    it "no side effects on the mean" do
      expect(data_1).to eq(data_1_dup)
      expect(data_2).to eq(data_2_dup)
      expect(data_3).to eq(data_3_dup)


      Healthcare::Utilities.mean(data_1)
      Healthcare::Utilities.mean(data_2)
      Healthcare::Utilities.mean(data_3)

      expect(data_1).to eq(data_1_dup)
      expect(data_2).to eq(data_2_dup)
      expect(data_3).to eq(data_3_dup)
    end

    it "no side effects on the median" do
      expect(data_1).to eq(data_1_dup)
      expect(data_2).to eq(data_2_dup)
      expect(data_3).to eq(data_3_dup)


      Healthcare::Utilities.median(data_1)
      Healthcare::Utilities.median(data_2)
      Healthcare::Utilities.median(data_3)

      expect(data_1).to eq(data_1_dup)
      expect(data_2).to eq(data_2_dup)
      expect(data_3).to eq(data_3_dup)
    end

    it "no side effects on the mode" do
      expect(data_1).to eq(data_1_dup)
      expect(data_2).to eq(data_2_dup)
      expect(data_3).to eq(data_3_dup)


      Healthcare::Utilities.mode(data_1)
      Healthcare::Utilities.mode(data_2)
      Healthcare::Utilities.mode(data_3)

      expect(data_1).to eq(data_1_dup)
      expect(data_2).to eq(data_2_dup)
      expect(data_3).to eq(data_3_dup)
    end

    it "no side effects on the maximum" do
      expect(data_1).to eq(data_1_dup)
      expect(data_2).to eq(data_2_dup)
      expect(data_3).to eq(data_3_dup)


      Healthcare::Utilities.maximum(data_1)
      Healthcare::Utilities.maximum(data_2)
      Healthcare::Utilities.maximum(data_3)

      expect(data_1).to eq(data_1_dup)
      expect(data_2).to eq(data_2_dup)
      expect(data_3).to eq(data_3_dup)
    end

    it "no side effects on the minimum" do
      expect(data_1).to eq(data_1_dup)
      expect(data_2).to eq(data_2_dup)
      expect(data_3).to eq(data_3_dup)


      Healthcare::Utilities.minimum(data_1)
      Healthcare::Utilities.minimum(data_2)
      Healthcare::Utilities.minimum(data_3)

      expect(data_1).to eq(data_1_dup)
      expect(data_2).to eq(data_2_dup)
      expect(data_3).to eq(data_3_dup)
    end

    it "no side effects on the deviation" do
      expect(data_1).to eq(data_1_dup)
      expect(data_2).to eq(data_2_dup)
      expect(data_3).to eq(data_3_dup)


      Healthcare::Utilities.deviation(data_1)
      Healthcare::Utilities.deviation(data_2)
      Healthcare::Utilities.deviation(data_3)

      expect(data_1).to eq(data_1_dup)
      expect(data_2).to eq(data_2_dup)
      expect(data_3).to eq(data_3_dup)
    end

    it "mean of Utilities always gives the same result" do
      mean_1 = Healthcare::Utilities.mean(data_1)
      mean_1_dup = Healthcare::Utilities.mean(data_1_dup)
      expect(mean_1).to eq(mean_1_dup)
    end

    it "median of Utilities always gives the same result" do
      median_1 = Healthcare::Utilities.median(data_1)
      median_1_dup = Healthcare::Utilities.median(data_1_dup)
      expect(median_1).to eq(median_1_dup)
    end

    it "mode of Utilities always gives the same result" do
      mode_1 = Healthcare::Utilities.mode(data_1)
      mode_1_dup = Healthcare::Utilities.mode(data_1_dup)
      expect(mode_1).to eq(mode_1_dup)
    end

    it "maximum of Utilities always gives the same result" do
      maximum_1 = Healthcare::Utilities.maximum(data_1)
      maximum_1_dup = Healthcare::Utilities.maximum(data_1_dup)
      expect(maximum_1).to eq(maximum_1_dup)
    end

    it "minimum of Utilities always gives the same result" do
      minimum_1 = Healthcare::Utilities.minimum(data_1)
      minimum_1_dup = Healthcare::Utilities.minimum(data_1_dup)
      expect(minimum_1).to eq(minimum_1_dup)
    end

    it "deviation of Utilities always gives the same result" do
      deviation_1 = Healthcare::Utilities.deviation(data_1)
      deviation_1_dup = Healthcare::Utilities.deviation(data_1_dup)
      expect(deviation_1).to eq(deviation_1_dup)
    end

    # tests of closures that capture context

    it "compose_statistic captures context" do
      statistic = Healthcare::Utilities.calculate_mean
      calculator = Healthcare::Utilities.compose_statistic(statistic)

      statistic = Healthcare::Utilities.calculate_median
      expect(calculator.call(data_1)).to eq(5.0) # median eq(1.0)
    end

    # function composition tests

    it "compose_statistic of Utilities responds correctly" do 
      expect(Healthcare::Utilities).to respond_to(:compose_statistic)
    end

    it "compose_statistic of Utilities has the correct type" do
      expect(Healthcare::Utilities.compose_statistic({})).to be_a(Proc)
    end

    it "Proc instance responds correctly" do 
      expect(Healthcare::Utilities.compose_statistic({})).to respond_to(:call)
    end

    it "compose_statistic of Utilities calls calculate_[mean|median|mode|maximum|minimum|deviation]" do
      expect(Healthcare::Utilities.compose_statistic(Healthcare::Utilities.calculate_mean)).to be_a(Proc)
      expect(Healthcare::Utilities.compose_statistic(Healthcare::Utilities.calculate_median)).to be_a(Proc)
      expect(Healthcare::Utilities.compose_statistic(Healthcare::Utilities.calculate_mode)).to be_a(Proc)
      expect(Healthcare::Utilities.compose_statistic(Healthcare::Utilities.calculate_maximum)).to be_a(Proc)
      expect(Healthcare::Utilities.compose_statistic(Healthcare::Utilities.calculate_minimum)).to be_a(Proc)
      expect(Healthcare::Utilities.compose_statistic(Healthcare::Utilities.calculate_deviation)).to be_a(Proc)
    end

    it "compose_statistic of Utilities calls calculate_[mean|median|mode|maximum|minimum|deviation] correct values" do
      mean_statistic = Healthcare::Utilities.compose_statistic(Healthcare::Utilities.calculate_mean)
      median_statistic = Healthcare::Utilities.compose_statistic(Healthcare::Utilities.calculate_mean)
      mode_statistic = Healthcare::Utilities.compose_statistic(Healthcare::Utilities.calculate_mode)
      maximum_statistic = Healthcare::Utilities.compose_statistic(Healthcare::Utilities.calculate_maximum)
      minimum_statistic = Healthcare::Utilities.compose_statistic(Healthcare::Utilities.calculate_minimum)
      deviation_statistic = Healthcare::Utilities.compose_statistic(Healthcare::Utilities.calculate_deviation)

      expect(mean_statistic.call(data_2)).to eq(nil)
      expect(median_statistic.call(data_2)).to eq(nil)
      expect(mode_statistic.call(data_2)).to eq(nil)
      expect(maximum_statistic.call(data_2)).to eq(nil)
      expect(minimum_statistic.call(data_2)).to eq(nil)
      expect(deviation_statistic.call(data_2)).to eq(nil)

      expect(mean_statistic.call(data_2) {}).to eq(nil)
      expect(median_statistic.call(data_2) {}).to eq(nil)
      expect(mode_statistic.call(data_2) {}).to eq(nil)
      expect(maximum_statistic.call(data_2) {}).to eq(nil)
      expect(minimum_statistic.call(data_2) {}).to eq(nil)
      expect(deviation_statistic.call(data_2) {}).to eq(nil)
    end

    # tests for the indicators

    surgical_service_1 = Healthcare::SurgicalService.new(1, "name", [], [], 100.0)

    sq1_ind1 = surgical_service_1.staff_per_operating_room
    sq1_ind2 = surgical_service_1.price_per_operating_room
    sq1_ind3 = surgical_service_1.price_per_staff

    surgical_service_indicators = [sq1_ind1, sq1_ind2, sq1_ind3]

    operating_room_1 = Healthcare::OperatingRoom.new(1, "name", "status", [])
    staff_1 = Healthcare::Staff.new(1, "name", "shift")
    staff_2 = Healthcare::Staff.new(2, "name", "shift")

    surgical_service_2 = Healthcare::SurgicalService.new(2, "name", [operating_room_1], [staff_1, staff_2], 100.0)

    sq2_ind1 = surgical_service_2.staff_per_operating_room
    sq2_ind2 = surgical_service_2.price_per_operating_room
    sq2_ind3 = surgical_service_2.price_per_staff

    surgical_service_set_indicators = [sq1_ind1, sq1_ind2, sq1_ind3,
                                                sq2_ind1, sq2_ind2, sq2_ind3]

    it "tests of the mean of Utilities correct values" do
      expect(Healthcare::Utilities.mean(surgical_service_indicators)).to eq((sq1_ind1 + sq1_ind2 + sq1_ind3)/3.0)
      expect(Healthcare::Utilities.mean(surgical_service_set_indicators)).to eq((sq1_ind1 + sq1_ind2 + sq1_ind3 + sq2_ind1 + sq2_ind2 + sq2_ind3)/6.0)
    end

    it "tests of the median of Utilities correct values" do
      expect(Healthcare::Utilities.median(surgical_service_indicators)).to eq(sq1_ind2)
      expect(Healthcare::Utilities.median(surgical_service_set_indicators)).to eq(sq1_ind3 + sq2_ind1 / 2.0)
    end

    it "tests of the mode of Utilities correct values" do
      expect(Healthcare::Utilities.mode(surgical_service_indicators)).to eq(sq1_ind1)
      expect(Healthcare::Utilities.mode(surgical_service_indicators)).to eq(sq1_ind2)
      expect(Healthcare::Utilities.mode(surgical_service_indicators)).to eq(sq1_ind3)

      expect(Healthcare::Utilities.mode(surgical_service_set_indicators)).to eq(sq1_ind1)
      expect(Healthcare::Utilities.mode(surgical_service_set_indicators)).to eq(sq1_ind2)
      expect(Healthcare::Utilities.mode(surgical_service_set_indicators)).to eq(sq1_ind3)
    end

    it "tests of the maximum of Utilities correct values" do
      expect(Healthcare::Utilities.maximum(surgical_service_indicators)).to eq(sq1_ind1)
      expect(Healthcare::Utilities.maximum(surgical_service_indicators)).to eq(sq1_ind2)
      expect(Healthcare::Utilities.maximum(surgical_service_indicators)).to eq(sq1_ind3)

      expect(Healthcare::Utilities.maximum(surgical_service_set_indicators)).to eq(sq2_ind2)
    end

    it "tests of the minimum of Utilities correct values" do
      expect(Healthcare::Utilities.minimum(surgical_service_indicators)).to eq(sq1_ind1)
      expect(Healthcare::Utilities.minimum(surgical_service_indicators)).to eq(sq1_ind2)
      expect(Healthcare::Utilities.minimum(surgical_service_indicators)).to eq(sq1_ind3)

      expect(Healthcare::Utilities.minimum(surgical_service_set_indicators)).to eq(sq1_ind1)
      expect(Healthcare::Utilities.minimum(surgical_service_set_indicators)).to eq(sq1_ind2)
      expect(Healthcare::Utilities.minimum(surgical_service_set_indicators)).to eq(sq1_ind3)
    end

    it "tests of the deviation of Utilities correct values" do
      expect(Healthcare::Utilities.deviation(surgical_service_indicators)).to eq(0.0)
      expect(Healthcare::Utilities.deviation(surgical_service_set_indicators)).to be_within(0.0001).of(37.97660)
    end
  end
end