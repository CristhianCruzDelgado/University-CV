# frozen_string_literal: true

RSpec.describe Healthcare do
  describe "Biosafety" do

    # Biosafety class tests

    it "class Biosafety has the correct type" do
      expect(Healthcare::Biosafety).to be_a(Class)
    end

    it "class Biosafety is a subclass of OperatingRoom" do
      expect(Healthcare::Biosafety.superclass).to eq(Healthcare::OperatingRoom)
    end

    # Biosafety instance tests
    
    it "Biosafety instance responds correctly" do
      expect(Healthcare::Biosafety).to respond_to(:new)
    end

    it "Biosafety instance works correctly" do
      expect { Healthcare::Biosafety.new(1, "", "", [], "ISO 5") }.not_to raise_error
      expect { Healthcare::Biosafety.new(1, "", "", [], "ISO 6") }.not_to raise_error
      expect { Healthcare::Biosafety.new(1, "", "", [], "ISO 7") }.not_to raise_error
    end

    it "Biosafety instance with an invalid specialty" do
      expect { Healthcare::Biosafety.new(1, "", "", [], "") }.to raise_error(ArgumentError)
    end

    biosafety = Healthcare::Biosafety.new(1, "name", "status", [], "ISO 5")

    it "Biosafety instance is an instance of Biosafety" do
      expect(biosafety).to be_instance_of(Healthcare::Biosafety)
    end

    # inheritance tests

    it "Biosafety instance has the correct type" do
      expect(biosafety).to be_a(Healthcare::Biosafety)
    end

    it "Biosafety instance is a OperatingRoom" do
      expect(biosafety).to be_a(Healthcare::OperatingRoom)
    end

    it "Biosafety instance is a Comparable" do
      expect(biosafety).to be_a(Comparable)
    end

    it "Biosafety instance is an Object and a BasicObject" do
      expect(biosafety).to be_a(Object)
      expect(biosafety).to be_a(BasicObject)
    end

    # Biosafety specific method tests

    it "initialize method of Biosafety does not respond" do
      expect(biosafety).not_to respond_to(:initialize)
    end

    it "initialize method of Biosafety is private" do
      expect { biosafety.initialize }.to raise_error(NoMethodError)
    end

    it "getter method type of Biosafety responds correctly" do
      expect(biosafety).to respond_to(:type)
    end

    it "getter method type of Biosafety correct values" do
      expect(biosafety.type).to eq("ISO 5")
    end

    it "setter method type of Biosafety does not exist" do
      expect { biosafety.type = "ISO 5" }.to raise_error(NoMethodError)
    end
    
    it "method to_s of Biosafety responds correctly" do
      expect(biosafety).to respond_to(:to_s)
    end

    it "method to_s of Biosafety has the correct type" do
      expect(biosafety.to_s).to be_a(String)
    end

    it "method to_s of Biosafety correct values" do
      expect(biosafety.to_s).to eq("name")
    end

    # polymorphism tests

    it "getter method id of OperatingRoom responds correctly" do
      expect(biosafety).to respond_to(:id)
    end

    it "getter method name of OperatingRoom responds correctly" do
      expect(biosafety).to respond_to(:name)
    end

    it "getter method status of OperatingRoom responds correctly" do
      expect(biosafety).to respond_to(:status)
    end

    it "getter method equipment of OperatingRoom responds correctly" do
      expect(biosafety).to respond_to(:equipment)
    end

    it "getter method add_equipment of OperatingRoom responds correctly" do
      expect(biosafety).to respond_to(:add_equipment)
    end

    it "getter method create_equipment of OperatingRoom responds correctly" do
      expect(biosafety).to respond_to(:create_equipment)
    end

    # Equality tests

    biosafety_ = Healthcare::Biosafety.new(2, "", "", [], "ISO 5")

    it "equality of values" do
      expect(biosafety == biosafety).to eq(true)
      expect(biosafety_ == biosafety_).to eq(true)
    end

    it "equality of values and class" do
      expect(biosafety.eql?(biosafety)).to eq(true)
      expect(biosafety_.eql?(biosafety_)).to eq(true)
    end

    it "equality of objects" do
      expect(biosafety.equal?(biosafety)).to eq(true)
      expect(biosafety_.equal?(biosafety_)).to eq(true)
    end

    it "inequality of values" do
      expect(biosafety == biosafety_).to eq(false)
      expect(biosafety_ == biosafety).to eq(false)
    end

    it "inequality with another class" do
      expect(biosafety == "").to eq(false)
      expect(biosafety_ == "").to eq(false)
    end

    it "inequality of values or class" do
      expect(biosafety.eql?(biosafety_)).to eq(false)
      expect(biosafety_.eql?(biosafety)).to eq(false)
    end

    it "inequality of objects" do
      expect(biosafety.equal?(biosafety_)).to eq(false)
      expect(biosafety_.equal?(biosafety)).to eq(false)
    end

    # Pruebas Comparable

    it "method <=> of OperatingRoom responds correctly" do
      expect(biosafety).to respond_to(:<=>)
    end

    it "Biosafety <=>: smaller values and smaller or equal values" do
      expect(biosafety < biosafety_).to eq(true)
      expect(biosafety <= biosafety_).to eq(true)

      expect(biosafety <= biosafety).to eq(true)
      expect(biosafety_ <= biosafety_).to eq(true)
    end

    it "Biosafety <=>: greater values and greater or equal values" do
      expect(biosafety_ > biosafety).to eq(true)
      expect(biosafety_ >= biosafety).to eq(true)

      expect(biosafety >= biosafety).to eq(true)
      expect(biosafety_ >= biosafety_).to eq(true)
    end

    it "Biosafety <=>: values in between" do
      biosafety__ = Healthcare::Biosafety.new(3, "", "", [], "ISO 5")
      expect(biosafety_.between?(biosafety, biosafety__)).to eq(true)
    end

    it "Biosafety <=>" do
      expect(biosafety <=> biosafety_).to eq(-1)

      expect(biosafety <=> biosafety).to eq(0)
      expect(biosafety <=> biosafety).to eq(0)

      expect(biosafety_ <=> biosafety).to eq(1)

      expect(biosafety <=> "").to eq(nil)
    end
  end
end