# frozen_string_literal: true

RSpec.describe Healthcare do
  describe "Anesthesiologist" do

    # Anesthesiologist class tests

    it "class Anesthesiologist has the correct type" do
      expect(Healthcare::Anesthesiologist).to be_a(Class)
    end

    it "class Anesthesiologist is a subclass of Staff" do
      expect(Healthcare::Anesthesiologist.superclass).to eq(Healthcare::Staff)
    end

    # Anesthesiologist instance tests
    
    it "Anesthesiologist instance responds correctly" do
      expect(Healthcare::Anesthesiologist).to respond_to(:new)
    end

    it "Anesthesiologist instance works correctly" do
      expect { Healthcare::Anesthesiologist.new(1, "", "") }.not_to raise_error
    end

    anesthesiologist = Healthcare::Anesthesiologist.new(1, "name", "shift")

    it "Anesthesiologist instance is an instance of Anesthesiologist" do
      expect(anesthesiologist).to be_instance_of(Healthcare::Anesthesiologist)
    end

    # inheritance tests

    it "Anesthesiologist instance has the correct type" do
      expect(anesthesiologist).to be_a(Healthcare::Anesthesiologist)
    end

    it "Anesthesiologist instance is a Staff" do
      expect(anesthesiologist).to be_a(Healthcare::Staff)
    end

    it "Anesthesiologist instance is a Comparable" do
      expect(anesthesiologist).to be_a(Comparable)
    end

    it "Anesthesiologist instance is an Object and a BasicObject" do
      expect(anesthesiologist).to be_a(Object)
      expect(anesthesiologist).to be_a(BasicObject)
    end

    # Anesthesiologist specific method tests

    it "initialize method of Anesthesiologist does not respond" do
      expect(anesthesiologist).not_to respond_to(:initialize)
    end

    it "initialize method of Anesthesiologist is private" do
      expect { anesthesiologist.initialize }.to raise_error(NoMethodError)
    end

    it "method to_s of Anesthesiologist responds correctly" do
      expect(anesthesiologist).to respond_to(:to_s)
    end

    it "method to_s of Anesthesiologist has the correct type" do
      expect(anesthesiologist.to_s).to be_a(String)
    end

    it "method to_s of Anesthesiologist correct values" do
      expect(anesthesiologist.to_s).to eq("name")
    end

    # polymorphism tests

    it "getter method id of Staff responds correctly" do
      expect(anesthesiologist).to respond_to(:id)
    end

    it "getter method name of Staff responds correctly" do
      expect(anesthesiologist).to respond_to(:name)
    end

    it "getter method shift of Staff responds correctly" do
      expect(anesthesiologist).to respond_to(:shift)
    end

    # Equality tests

    anesthesiologist_ = Healthcare::Anesthesiologist.new(2, "", "")

    it "equality of values" do
      expect(anesthesiologist == anesthesiologist).to eq(true)
      expect(anesthesiologist_ == anesthesiologist_).to eq(true)
    end

    it "equality of values and class" do
      expect(anesthesiologist.eql?(anesthesiologist)).to eq(true)
      expect(anesthesiologist_.eql?(anesthesiologist_)).to eq(true)
    end

    it "equality of objects" do
      expect(anesthesiologist.equal?(anesthesiologist)).to eq(true)
      expect(anesthesiologist_.equal?(anesthesiologist_)).to eq(true)
    end

    it "inequality of values" do
      expect(anesthesiologist == anesthesiologist_).to eq(false)
      expect(anesthesiologist_ == anesthesiologist).to eq(false)
    end

    it "inequality with another class" do
      expect(anesthesiologist == "").to eq(false)
      expect(anesthesiologist_ == "").to eq(false)
    end

    it "inequality of values or class" do
      expect(anesthesiologist.eql?(anesthesiologist_)).to eq(false)
      expect(anesthesiologist_.eql?(anesthesiologist)).to eq(false)
    end

    it "inequality of objects" do
      expect(anesthesiologist.equal?(anesthesiologist_)).to eq(false)
      expect(anesthesiologist_.equal?(anesthesiologist)).to eq(false)
    end

    # Pruebas Comparable

    it "method <=> of Staff responds correctly" do
      expect(anesthesiologist).to respond_to(:<=>)
    end

    it "Anesthesiologist <=>: smaller values and smaller or equal values" do
      expect(anesthesiologist < anesthesiologist_).to eq(true)
      expect(anesthesiologist <= anesthesiologist_).to eq(true)

      expect(anesthesiologist <= anesthesiologist).to eq(true)
      expect(anesthesiologist_ <= anesthesiologist_).to eq(true)
    end

    it "Anesthesiologist <=>: greater values and greater or equal values" do
      expect(anesthesiologist_ > anesthesiologist).to eq(true)
      expect(anesthesiologist_ >= anesthesiologist).to eq(true)

      expect(anesthesiologist >= anesthesiologist).to eq(true)
      expect(anesthesiologist_ >= anesthesiologist_).to eq(true)
    end

    it "Anesthesiologist <=>: values in between" do
      anesthesiologist__ = Healthcare::Anesthesiologist.new(3, "", "")
      expect(anesthesiologist_.between?(anesthesiologist, anesthesiologist__)).to eq(true)
    end

    it "Anesthesiologist <=>" do
      expect(anesthesiologist <=> anesthesiologist_).to eq(-1)

      expect(anesthesiologist <=> anesthesiologist).to eq(0)
      expect(anesthesiologist <=> anesthesiologist).to eq(0)

      expect(anesthesiologist_ <=> anesthesiologist).to eq(1)

      expect(anesthesiologist <=> "").to eq(nil)
    end
  end
end