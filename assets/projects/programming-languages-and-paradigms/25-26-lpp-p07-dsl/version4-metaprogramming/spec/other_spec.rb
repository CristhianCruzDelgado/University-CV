# frozen_string_literal: true

RSpec.describe Healthcare do
  describe "Other" do

    # Other class tests

    it "class Other has the correct type" do
      expect(Healthcare::Other).to be_a(Class)
    end

    it "class Other is a subclass of Staff" do
      expect(Healthcare::Other.superclass).to eq(Healthcare::Staff)
    end

    # Other instance tests
    
    it "Other instance responds correctly" do
      expect(Healthcare::Other).to respond_to(:new)
    end

    it "Other instance works correctly" do
      expect { Healthcare::Other.new(1, "", "", "circulating nurse") }.not_to raise_error
      expect { Healthcare::Other.new(1, "", "", "resident") }.not_to raise_error
      expect { Healthcare::Other.new(1, "", "", "student") }.not_to raise_error
    end

    it "Other instance with an invalid specialty" do
      expect { Healthcare::Other.new(1, "", "", "") }.to raise_error(ArgumentError)
    end

    other = Healthcare::Other.new(1, "name", "shift", "circulating nurse")

    it "Other instance is an instance of Other" do
      expect(other).to be_instance_of(Healthcare::Other)
    end

    # inheritance tests

    it "Other instance has the correct type" do
      expect(other).to be_a(Healthcare::Other)
    end

    it "Other instance is a Staff" do
      expect(other).to be_a(Healthcare::Staff)
    end

    it "Other instance is a Comparable" do
      expect(other).to be_a(Comparable)
    end

    it "Other instance is an Object and a BasicObject" do
      expect(other).to be_a(Object)
      expect(other).to be_a(BasicObject)
    end

    # Other specific method tests

    it "initialize method of Other does not respond" do
      expect(other).not_to respond_to(:initialize)
    end

    it "initialize method of Other is private" do
      expect { other.initialize }.to raise_error(NoMethodError)
    end

    it "getter method specialty of Other responds correctly" do
      expect(other).to respond_to(:specialty)
    end

    it "getter method specialty of Other correct values" do
      expect(other.specialty).to eq("circulating nurse")
    end

    it "setter method specialty of Other does not exist" do
      expect { other.specialty = "resident" }.to raise_error(NoMethodError)
    end

    it "method to_s of Other responds correctly" do
      expect(other).to respond_to(:to_s)
    end

    it "method to_s of Other has the correct type" do
      expect(other.to_s).to be_a(String)
    end

    it "method to_s of Other correct values" do
      expect(other.to_s).to eq("name")
    end

    # polymorphism tests

    it "getter method id of Staff responds correctly" do
      expect(other).to respond_to(:id)
    end

    it "getter method name of Staff responds correctly" do
      expect(other).to respond_to(:name)
    end

    it "getter method shift of Staff responds correctly" do
      expect(other).to respond_to(:shift)
    end

    # Equality tests

    other_ = Healthcare::Other.new(2, "", "", "circulating nurse")

    it "equality of values" do
      expect(other == other).to eq(true)
      expect(other_ == other_).to eq(true)
    end

    it "equality of values and class" do
      expect(other.eql?(other)).to eq(true)
      expect(other_.eql?(other_)).to eq(true)
    end

    it "equality of objects" do
      expect(other.equal?(other)).to eq(true)
      expect(other_.equal?(other_)).to eq(true)
    end

    it "inequality of values" do
      expect(other == other_).to eq(false)
      expect(other_ == other).to eq(false)
    end

    it "inequality with another class" do
      expect(other == "").to eq(false)
      expect(other_ == "").to eq(false)
    end

    it "inequality of values or class" do
      expect(other.eql?(other_)).to eq(false)
      expect(other_.eql?(other)).to eq(false)
    end

    it "inequality of objects" do
      expect(other.equal?(other_)).to eq(false)
      expect(other_.equal?(other)).to eq(false)
    end

    # Pruebas Comparable

    it "method <=> of Staff responds correctly" do
      expect(other).to respond_to(:<=>)
    end

    it "Other <=>: smaller values and smaller or equal values" do
      expect(other < other_).to eq(true)
      expect(other <= other_).to eq(true)

      expect(other <= other).to eq(true)
      expect(other_ <= other_).to eq(true)
    end

    it "Other <=>: greater values and greater or equal values" do
      expect(other_ > other).to eq(true)
      expect(other_ >= other).to eq(true)

      expect(other >= other).to eq(true)
      expect(other_ >= other_).to eq(true)
    end

    it "Other <=>: values in between" do
      other__ = Healthcare::Other.new(3, "", "", "circulating nurse")
      expect(other_.between?(other, other__)).to eq(true)
    end

    it "Other <=>" do
      expect(other <=> other_).to eq(-1)

      expect(other <=> other).to eq(0)
      expect(other <=> other).to eq(0)

      expect(other_ <=> other).to eq(1)

      expect(other <=> "").to eq(nil)
    end
  end
end