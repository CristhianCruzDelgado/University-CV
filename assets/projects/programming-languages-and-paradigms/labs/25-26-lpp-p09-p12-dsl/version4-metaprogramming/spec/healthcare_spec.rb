# frozen_string_literal: true

RSpec.describe Healthcare do
  describe "Healthcare" do

    it "module Healthcare has the correct type" do
      expect(Healthcare).to be_a(Module)
    end

    it "inheritance tests of Class and Module in Ruby" do
      expect(Class.superclass).to eq(Module)
      expect(Module.superclass).to eq(Object)
      expect(Object.superclass).to eq(BasicObject)
    end

    it "inheritance tests of Integer in Ruby" do
      expect(Integer.superclass).to eq(Numeric)
    end

    it "Integer instance is an instance of Integer" do
      expect(0).to be_instance_of(Integer)
    end

    it "method to_f of Integer responds correctly" do
      expect(0).to respond_to(:to_f)
    end

    it "inheritance tests of Float in Ruby" do
      expect(Float.superclass).to eq(Numeric)
    end

    it "inheritance tests of Numeric in Ruby" do 
      expect(Numeric.superclass).to eq(Object)
    end

    it "class Numeric includes Comparable" do 
      expect(Numeric).to include(Comparable)
    end

    it "inheritance tests of String in Ruby" do
      expect(String.superclass).to eq(Object)
    end

    it "class String includes Comparable" do 
      expect(String).to include(Comparable)
    end

    it "inheritance tests of Array in Ruby" do
      expect(Array.superclass).to eq(Object)
    end

    it "Array instance is an instance of Array" do
      expect([]).to be_instance_of(Array)
    end

    it "method size of Array responds correctly" do
      expect([]).to respond_to(:size)
    end

    it "method sort of Array responds correctly" do
      expect([]).to respond_to(:sort)
    end

    it "method tally of Array responds correctly" do
      expect([]).to respond_to(:tally)
    end

    it "method sum of Array responds correctly" do
      expect([]).to respond_to(:sum)
    end

    it "method join of Array responds correctly" do
      expect([]).to respond_to(:join)
    end

    it "method each of Array responds correctly" do
      expect([]).to respond_to(:each)
    end

    it "method select of Enumerable responds correctly" do
      expect(Enumerable.instance_methods).to include(:select)
      expect([]).to respond_to(:select)
    end

    it "method max_by of Enumerable responds correctly" do
      expect(Enumerable.instance_methods).to include(:max_by)
      expect([]).to respond_to(:max_by)
    end

    it "method min_by of Enumerable responds correctly" do
      expect(Enumerable.instance_methods).to include(:min_by)
      expect([]).to respond_to(:min_by)
    end

    it "method max of Enumerable responds correctly" do
      expect(Enumerable.instance_methods).to include(:max)
      expect([]).to respond_to(:max)
    end

    it "method min of Enumerable responds correctly" do
      expect(Enumerable.instance_methods).to include(:min)
      expect([]).to respond_to(:min)
    end

    it "method reduce of Enumerable responds correctly" do
      expect(Enumerable.instance_methods).to include(:reduce)
      expect([]).to respond_to(:reduce)
    end

    it "method map of Enumerable responds correctly" do
      expect(Enumerable.instance_methods).to include(:map)
      expect([]).to respond_to(:map)
    end

    it "class Array includes Enumerable" do
      expect(Array).to include(Enumerable)
    end

    it "module Comparable has the correct type" do
      expect(Comparable).to be_a(Module)
    end

    it "module Enumerable has the correct type" do
      expect(Enumerable).to be_a(Module)
    end

    # additional method tests for Healthcare

    operating_room__ = Healthcare::OperatingRoom.new(1, "name", "status", [])
    staff__ = Healthcare::Staff.new(1, "name", "shift")
    surgical_service__ = Healthcare::SurgicalService.new(1, "name", [operating_room__], [staff__], 1.0)

    it "method total_operating_room_count of Healthcare responds correctly" do
      expect(Healthcare).to respond_to(:total_operating_room_count)
    end

    it "method total_operating_room_count of Healthcare has the correct type" do
      expect(Healthcare.total_operating_room_count([])).to be_a(Integer)
    end

    it "method total_operating_room_count of Healthcare correct values" do
      expect(Healthcare.total_operating_room_count([])).to eq(0)
      expect(Healthcare.total_operating_room_count([surgical_service__])).to eq(surgical_service__.operating_room_count)
      expect(Healthcare.total_operating_room_count([surgical_service__, surgical_service__])
        ).to eq(surgical_service__.operating_room_count + surgical_service__.operating_room_count)
    end  

    it "method total_staff_count of Healthcare responds correctly" do
      expect(Healthcare).to respond_to(:total_staff_count)
    end

    it "method total_staff_count of Healthcare has the correct type" do
      expect(Healthcare.total_staff_count([])).to be_a(Integer)
    end

    it "method total_staff_count of Healthcare correct values" do
      expect(Healthcare.total_staff_count([])).to eq(0)
      expect(Healthcare.total_staff_count([surgical_service__])).to eq(surgical_service__.staff_count)
      expect(Healthcare.total_staff_count([surgical_service__, surgical_service__])
        ).to eq(surgical_service__.staff_count + surgical_service__.staff_count)
    end  

    it "method merge_services of Healthcare responds correctly" do
      expect(Healthcare).to respond_to(:merge_services)
    end

    it "method merge_services of Healthcare has the correct type" do
      expect(Healthcare.merge_services(surgical_service__, surgical_service__)).to be_a(Healthcare::SurgicalService)
    end

    it "method merge_services of Healthcare correct values" do
      surgical_service___ = surgical_service__ + surgical_service__
      expect(Healthcare.merge_services(surgical_service__, surgical_service__)).to eq(surgical_service___)
    end   
  end
end