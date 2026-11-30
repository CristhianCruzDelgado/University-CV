# frozen_string_literal: true

RSpec.describe Healthcare do
  describe "Surgeon" do

    # Surgeon class tests

    it "class Surgeon has the correct type" do
      expect(Healthcare::Surgeon).to be_a(Class)
    end

    it "class Surgeon is a subclass of Staff" do
      expect(Healthcare::Surgeon.superclass).to eq(Healthcare::Staff)
    end

    # Surgeon instance tests
    
    it "Surgeon instance responds correctly" do
      expect(Healthcare::Surgeon).to respond_to(:new)
    end

    it "Surgeon instance works correctly" do
      expect { Healthcare::Surgeon.new(1, "", "") }.not_to raise_error
    end

    surgeon = Healthcare::Surgeon.new(1, "name", "shift")

    it "Surgeon instance is an instance of Surgeon" do
      expect(surgeon).to be_instance_of(Healthcare::Surgeon)
    end

    # inheritance tests

    it "Surgeon instance has the correct type" do
      expect(surgeon).to be_a(Healthcare::Surgeon)
    end

    it "Surgeon instance is a Staff" do
      expect(surgeon).to be_a(Healthcare::Staff)
    end

    it "Surgeon instance is a Comparable" do
      expect(surgeon).to be_a(Comparable)
    end

    it "Surgeon instance is an Object and a BasicObject" do
      expect(surgeon).to be_a(Object)
      expect(surgeon).to be_a(BasicObject)
    end

    # Surgeon specific method tests

    it "initialize method of Surgeon does not respond" do
      expect(surgeon).not_to respond_to(:initialize)
    end

    it "initialize method of Surgeon is private" do
      expect { surgeon.initialize }.to raise_error(NoMethodError)
    end

    it "method to_s of Surgeon responds correctly" do
      expect(surgeon).to respond_to(:to_s)
    end

    it "method to_s of Surgeon has the correct type" do
      expect(surgeon.to_s).to be_a(String)
    end

    it "method to_s of Surgeon correct values" do
      expect(surgeon.to_s).to eq("name")
    end

    # polymorphism tests

    it "getter method id of Staff responds correctly" do
      expect(surgeon).to respond_to(:id)
    end

    it "getter method name of Staff responds correctly" do
      expect(surgeon).to respond_to(:name)
    end

    it "getter method shift of Staff responds correctly" do
      expect(surgeon).to respond_to(:shift)
    end

    # Equality tests

    surgeon_ = Healthcare::Surgeon.new(2, "", "")

    it "equality of values" do
      expect(surgeon == surgeon).to eq(true)
      expect(surgeon_ == surgeon_).to eq(true)
    end

    it "equality of values and class" do
      expect(surgeon.eql?(surgeon)).to eq(true)
      expect(surgeon_.eql?(surgeon_)).to eq(true)
    end

    it "equality of objects" do
      expect(surgeon.equal?(surgeon)).to eq(true)
      expect(surgeon_.equal?(surgeon_)).to eq(true)
    end

    it "inequality of values" do
      expect(surgeon == surgeon_).to eq(false)
      expect(surgeon_ == surgeon).to eq(false)
    end

    it "inequality with another class" do
      expect(surgeon == "").to eq(false)
      expect(surgeon_ == "").to eq(false)
    end

    it "inequality of values or class" do
      expect(surgeon.eql?(surgeon_)).to eq(false)
      expect(surgeon_.eql?(surgeon)).to eq(false)
    end

    it "inequality of objects" do
      expect(surgeon.equal?(surgeon_)).to eq(false)
      expect(surgeon_.equal?(surgeon)).to eq(false)
    end

    # Pruebas Comparable

    it "method <=> of Staff responds correctly" do
      expect(surgeon).to respond_to(:<=>)
    end

    it "Surgeon <=>: smaller values and smaller or equal values" do
      expect(surgeon < surgeon_).to eq(true)
      expect(surgeon <= surgeon_).to eq(true)

      expect(surgeon <= surgeon).to eq(true)
      expect(surgeon_ <= surgeon_).to eq(true)
    end

    it "Surgeon <=>: greater values and greater or equal values" do
      expect(surgeon_ > surgeon).to eq(true)
      expect(surgeon_ >= surgeon).to eq(true)

      expect(surgeon >= surgeon).to eq(true)
      expect(surgeon_ >= surgeon_).to eq(true)
    end

    it "Surgeon <=>: values in between" do
      surgeon__ = Healthcare::Surgeon.new(3, "", "")
      expect(surgeon_.between?(surgeon, surgeon__)).to eq(true)
    end

    it "Surgeon <=>" do
      expect(surgeon <=> surgeon_).to eq(-1)

      expect(surgeon <=> surgeon).to eq(0)
      expect(surgeon <=> surgeon).to eq(0)

      expect(surgeon_ <=> surgeon).to eq(1)

      expect(surgeon <=> "").to eq(nil)
    end
  end
end