# frozen_string_literal: true

RSpec.describe Healthcare do
  describe "Functional" do

    # Functional class tests

    it "class Functional has the correct type" do
      expect(Healthcare::Functional).to be_a(Class)
    end

    it "class Functional is a subclass of OperatingRoom" do
      expect(Healthcare::Functional.superclass).to eq(Healthcare::OperatingRoom)
    end

    # Functional instance tests
    
    it "Functional instance responds correctly" do
      expect(Healthcare::Functional).to respond_to(:new)
    end

    it "Functional instance works correctly" do
      expect { Healthcare::Functional.new(1, "", "", [], "Grade A") }.not_to raise_error
      expect { Healthcare::Functional.new(1, "", "", [], "Grade B") }.not_to raise_error
      expect { Healthcare::Functional.new(1, "", "", [], "Grade C") }.not_to raise_error
    end

    it "Functional instance with an invalid specialty" do
      expect { Healthcare::Functional.new(1, "", "", [], "") }.to raise_error(ArgumentError)
    end

    functional = Healthcare::Functional.new(1, "name", "status", [], "Grade A")

    it "Functional instance is an instance of Functional" do
      expect(functional).to be_instance_of(Healthcare::Functional)
    end

    # inheritance tests

    it "Functional instance has the correct type" do
      expect(functional).to be_a(Healthcare::Functional)
    end

    it "Functional instance is a OperatingRoom" do
      expect(functional).to be_a(Healthcare::OperatingRoom)
    end

    it "Functional instance is a Comparable" do
      expect(functional).to be_a(Comparable)
    end

    it "Functional instance is an Object and a BasicObject" do
      expect(functional).to be_a(Object)
      expect(functional).to be_a(BasicObject)
    end

    # Functional specific method tests

    it "initialize method of Functional does not respond" do
      expect(functional).not_to respond_to(:initialize)
    end

    it "initialize method of Functional is private" do
      expect { functional.initialize }.to raise_error(NoMethodError)
    end

    it "getter method grade of Functional responds correctly" do
      expect(functional).to respond_to(:grade)
    end

    it "getter method grade of Functional correct values" do
      expect(functional.grade).to eq("Grade A")
    end

    it "setter method grade of Functional does not exist" do
      expect { functional.grade = "Grade A" }.to raise_error(NoMethodError)
    end

    it "method to_s of Functional responds correctly" do
      expect(functional).to respond_to(:to_s)
    end

    it "method to_s of Functional has the correct type" do
      expect(functional.to_s).to be_a(String)
    end

    it "method to_s of Functional correct values" do
      expect(functional.to_s).to eq("name")
    end

    # polymorphism tests

    it "getter method id of OperatingRoom responds correctly" do
      expect(functional).to respond_to(:id)
    end

    it "getter method name of OperatingRoom responds correctly" do
      expect(functional).to respond_to(:name)
    end

    it "getter method status of OperatingRoom responds correctly" do
      expect(functional).to respond_to(:status)
    end

    it "getter method equipment of OperatingRoom responds correctly" do
      expect(functional).to respond_to(:equipment)
    end

    it "getter method add_equipment of OperatingRoom responds correctly" do
      expect(functional).to respond_to(:add_equipment)
    end

    it "getter method create_equipment of OperatingRoom responds correctly" do
      expect(functional).to respond_to(:create_equipment)
    end

    # Equality tests

    functional_ = Healthcare::Functional.new(2, "", "", [], "Grade 5")

    it "equality of values" do
      expect(functional == functional).to eq(true)
      expect(functional_ == functional_).to eq(true)
    end

    it "equality of values and class" do
      expect(functional.eql?(functional)).to eq(true)
      expect(functional_.eql?(functional_)).to eq(true)
    end

    it "equality of objects" do
      expect(functional.equal?(functional)).to eq(true)
      expect(functional_.equal?(functional_)).to eq(true)
    end

    it "inequality of values" do
      expect(functional == functional_).to eq(false)
      expect(functional_ == functional).to eq(false)
    end

    it "inequality with another class" do
      expect(functional == "").to eq(false)
      expect(functional_ == "").to eq(false)
    end

    it "inequality of values or class" do
      expect(functional.eql?(functional_)).to eq(false)
      expect(functional_.eql?(functional)).to eq(false)
    end

    it "inequality of objects" do
      expect(functional.equal?(functional_)).to eq(false)
      expect(functional_.equal?(functional)).to eq(false)
    end

    # Pruebas Comparable

    it "method <=> of OperatingRoom responds correctly" do
      expect(functional).to respond_to(:<=>)
    end

    it "Functional <=>: smaller values and smaller or equal values" do
      expect(functional < functional_).to eq(true)
      expect(functional <= functional_).to eq(true)

      expect(functional <= functional).to eq(true)
      expect(functional_ <= functional_).to eq(true)
    end

    it "Functional <=>: greater values and greater or equal values" do
      expect(functional_ > functional).to eq(true)
      expect(functional_ >= functional).to eq(true)

      expect(functional >= functional).to eq(true)
      expect(functional_ >= functional_).to eq(true)
    end

    it "Functional <=>: values in between" do
      functional__ = Healthcare::Functional.new(3, "", "", [], "Grade A")
      expect(functional_.between?(functional, functional__)).to eq(true)
    end

    it "Functional <=>" do
      expect(functional <=> functional_).to eq(-1)

      expect(functional <=> functional).to eq(0)
      expect(functional <=> functional).to eq(0)

      expect(functional_ <=> functional).to eq(1)

      expect(functional <=> "").to eq(nil)
    end
  end
end