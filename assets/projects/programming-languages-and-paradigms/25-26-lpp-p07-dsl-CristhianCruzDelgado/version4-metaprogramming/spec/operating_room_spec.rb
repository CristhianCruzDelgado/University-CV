# frozen_string_literal: true

RSpec.describe Healthcare do
  describe "OperatingRoom" do

    # OperatingRoom class tests

    it "class OperatingRoom has the correct type" do
      expect(Healthcare::OperatingRoom).to be_a(Class)
    end

    it "class OperatingRoom is a subclass of Object" do
      expect(Healthcare::OperatingRoom.superclass).to eq(Object)
    end

    it "class OperatingRoom includes Comparable" do
      expect(Healthcare::OperatingRoom).to include(Comparable)
    end

    # OperatingRoom instance tests
    
    it "OperatingRoom instance responds correctly" do
      expect(Healthcare::OperatingRoom).to respond_to(:new)
    end

    it "OperatingRoom instance works correctly" do
      expect { Healthcare::OperatingRoom.new(1, "", "", []) }.not_to raise_error
    end

    operating_room = Healthcare::OperatingRoom.new(1, "name", "status", [])

    it "OperatingRoom instance is an instance of OperatingRoom" do
      expect(operating_room).to be_instance_of(Healthcare::OperatingRoom)
    end

    # inheritance tests

    it "OperatingRoom instance has the correct type" do
      expect(operating_room).to be_a(Healthcare::OperatingRoom)
    end

    it "OperatingRoom instance is a Comparable" do
      expect(operating_room).to be_a(Comparable)
    end

    it "OperatingRoom instance is an Object and a BasicObject" do
      expect(operating_room).to be_a(Object)
      expect(operating_room).to be_a(BasicObject)
    end

    # OperatingRoom specific method tests

    it "initialize method of OperatingRoom does not respond" do
      expect(operating_room).not_to respond_to(:initialize)
    end

    it "initialize method of OperatingRoom is private" do
      expect { operating_room.initialize }.to raise_error(NoMethodError)
    end

    it "getter method id of OperatingRoom responds correctly" do
      expect(operating_room).to respond_to(:id)
    end

    it "getter method id of OperatingRoom has the correct type" do
      expect(operating_room.id).to be_a(Integer)
    end

    it "getter method id of OperatingRoom correct values" do
      expect(operating_room.id).to eq(1)
    end

    it "setter method id of OperatingRoom does not exist" do
      expect { operating_room.id = 2 }.to raise_error(NoMethodError)
    end

    it "getter method name of OperatingRoom responds correctly" do
      expect(operating_room).to respond_to(:name)
    end

    it "getter method name of OperatingRoom has the correct type" do
      expect(operating_room.name).to be_a(String)
    end

    it "getter method name of OperatingRoom correct values" do
      expect(operating_room.name).to eq("name")
    end
    
    it "setter method name of OperatingRoom does not exist" do
      expect { operating_room.name = "" }.to raise_error(NoMethodError)
    end

    it "getter method status of OperatingRoom responds correctly" do
      expect(operating_room).to respond_to(:status)
    end

    it "getter method status of OperatingRoom has the correct type" do
      expect(operating_room.status).to be_a(String)
    end

    it "getter method statuses of OperatingRoom correct values" do
      expect(operating_room.status).to eq("status")
    end

    it "setter method status of OperatingRoom does not exist" do
      expect { operating_room.status = "" }.to raise_error(NoMethodError)
    end

    it "getter method equipment of OperatingRoom responds correctly" do
      expect(operating_room).to respond_to(:equipment)
    end

    it "getter method equipment of OperatingRoom has the correct type" do
      expect(operating_room.equipment).to be_a(Array)
    end

    it "getter method equipment of OperatingRoom correct values" do
      expect(operating_room.equipment).to eq([])
    end

    it "setter method equipment of OperatingRoom does not exist" do
      expect { operating_room.equipment = [] }.to raise_error(NoMethodError)
    end

    it "method to_s of OperatingRoom responds correctly" do
      expect(operating_room).to respond_to(:to_s)
    end

    it "method to_s of OperatingRoom has the correct type" do
      expect(operating_room.to_s).to be_a(String)
    end

    it "method to_s of OperatingRoom correct values" do
      expect(operating_room.to_s).to eq("name")
    end

    # Equality tests

    operating_room_ = Healthcare::OperatingRoom.new(2, "", "", [])

    it "equality of values" do
      expect(operating_room == operating_room).to eq(true)
      expect(operating_room_ == operating_room_).to eq(true)
    end

    it "equality of values and class" do
      expect(operating_room.eql?(operating_room)).to eq(true)
      expect(operating_room_.eql?(operating_room_)).to eq(true)
    end

    it "equality of objects" do
      expect(operating_room.equal?(operating_room)).to eq(true)
      expect(operating_room_.equal?(operating_room_)).to eq(true)
    end

    it "inequality of values" do
      expect(operating_room == operating_room_).to eq(false)
      expect(operating_room_ == operating_room).to eq(false)
    end

    it "inequality with another class" do
      expect(operating_room == "").to eq(false)
      expect(operating_room_ == "").to eq(false)
    end

    it "inequality of values or class" do
      expect(operating_room.eql?(operating_room_)).to eq(false)
      expect(operating_room_.eql?(operating_room)).to eq(false)
    end

    it "inequality of objects" do
      expect(operating_room.equal?(operating_room_)).to eq(false)
      expect(operating_room_.equal?(operating_room)).to eq(false)
    end

    # Pruebas Comparable

    it "method <=> of OperatingRoom responds correctly" do
      expect(operating_room).to respond_to(:<=>)
    end

    it "OperatingRoom <=>: smaller values and smaller or equal values" do
      expect(operating_room < operating_room_).to eq(true)
      expect(operating_room <= operating_room_).to eq(true)

      expect(operating_room <= operating_room).to eq(true)
      expect(operating_room_ <= operating_room_).to eq(true)
    end

    it "OperatingRoom <=>: greater values and greater or equal values" do
      expect(operating_room_ > operating_room).to eq(true)
      expect(operating_room_ >= operating_room).to eq(true)

      expect(operating_room >= operating_room).to eq(true)
      expect(operating_room_ >= operating_room_).to eq(true)
    end

    it "OperatingRoom <=>: values in between" do
      operating_room__ = Healthcare::OperatingRoom.new(3, "", "", [])
      expect(operating_room_.between?(operating_room, operating_room__)).to eq(true)
    end

    it "OperatingRoom <=>" do
      expect(operating_room <=> operating_room_).to eq(-1)

      expect(operating_room <=> operating_room).to eq(0)
      expect(operating_room <=> operating_room).to eq(0)

      expect(operating_room_ <=> operating_room).to eq(1)

      expect(operating_room <=> "").to eq(nil)
    end

    # equipment tests

    staff_member = Healthcare::Staff.new(1, "name", "shift")

    it "method add_equipment of OperatingRoom responds correctly" do
      expect(operating_room).to respond_to(:add_equipment)
    end

    it "method add_equipment of OperatingRoom has the correct type" do
      expect(operating_room.add_equipment(staff_member)).to be_a(Array)
    end

    it "method add_equipment of OperatingRoom correct values" do
      expect(operating_room.add_equipment(staff_member)).to eq([staff_member, staff_member])
    end

    it "method create_equipment of OperatingRoom responds correctly" do
      expect(operating_room).to respond_to(:create_equipment)
    end

    it "method create_equipment of OperatingRoom has the correct type" do
      expect(operating_room.create_equipment([])).to be_a(Array)
    end

    it "method create_equipment of OperatingRoom correct values" do
      expect(operating_room.create_equipment([])).to eq([])
    end

    ###########################################################################

    it "method operating_room_count of OperatingRoom responds correctly" do
      expect(Healthcare::OperatingRoom).to respond_to(:operating_room_count)
    end

    it "method operating_room_count of OperatingRoom has the correct type" do
      expect(Healthcare::OperatingRoom.operating_room_count).to be_a(Integer)
    end

    it "method operating_room_count of OperatingRoom correct values" do
      expect(Healthcare::OperatingRoom.operating_room_count).to eq(18)
    end

  end
end