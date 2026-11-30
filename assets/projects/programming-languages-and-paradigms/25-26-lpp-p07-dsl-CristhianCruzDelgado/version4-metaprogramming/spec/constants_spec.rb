# frozen_string_literal: true

RSpec.describe Healthcare do
  describe "Constants" do
    
    it "constants defined correctly" do
      expect(Healthcare.const_defined?(:OUTPATIENT_CARE)).to eq(true)
      expect(Healthcare.const_defined?(:EMERGENCY_CARE)).to eq(true)
      expect(Healthcare.const_defined?(:SURGICAL_CARE)).to eq(true)
      expect(Healthcare.const_defined?(:HOSPITALIZATION)).to eq(true)
      expect(Healthcare.const_defined?(:HOME_CARE)).to eq(true)
      expect(Healthcare.const_defined?(:RESIDENTIAL_CARE)).to eq(true)
    end

    it "constants have the correct type" do
      expect(Healthcare::OUTPATIENT_CARE).to be_a(Symbol)
      expect(Healthcare::EMERGENCY_CARE).to be_a(Symbol)
      expect(Healthcare::SURGICAL_CARE).to be_a(Symbol)
      expect(Healthcare::HOSPITALIZATION).to be_a(Symbol)
      expect(Healthcare::HOME_CARE).to be_a(Symbol)
      expect(Healthcare::RESIDENTIAL_CARE).to be_a(Symbol)
    end

    it "constant values are correct" do
      expect(Healthcare::OUTPATIENT_CARE).to eq(:outpatient)
      expect(Healthcare::EMERGENCY_CARE).to eq(:emergency)
      expect(Healthcare::SURGICAL_CARE).to eq(:surgical)
      expect(Healthcare::HOSPITALIZATION).to eq(:hospitalization)
      expect(Healthcare::HOME_CARE).to eq(:home)
      expect(Healthcare::RESIDENTIAL_CARE).to eq(:residential)
    end
  end
end