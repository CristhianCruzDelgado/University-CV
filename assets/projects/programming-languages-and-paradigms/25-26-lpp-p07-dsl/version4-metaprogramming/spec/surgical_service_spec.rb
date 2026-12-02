# frozen_string_literal: true

# frozen_string_literal: true

RSpec.describe Healthcare do
  describe "SurgicalService" do

    # SurgicalService class tests

    it "class SurgicalService has the correct type" do
      expect(Healthcare::SurgicalService).to be_a(Class)
    end

    it "class SurgicalService is a subclass of Object" do
      expect(Healthcare::SurgicalService.superclass).to eq(Object)
    end

    it "class SurgicalService includes Comparable" do
      expect(Healthcare::SurgicalService).to include(Comparable)
    end

    # SurgicalService instance tests
    
    it "SurgicalService instance responds correctly" do
      expect(Healthcare::SurgicalService).to respond_to(:new)
    end

    it "SurgicalService instance works correctly" do
      expect { Healthcare::SurgicalService.new(1, "", [], [], 1.0) }.not_to raise_error
    end

    surgical_service = Healthcare::SurgicalService.new(1, "name", [], [], 1.0)

    it "SurgicalService instance is an instance of SurgicalService" do
      expect(surgical_service).to be_instance_of(Healthcare::SurgicalService)
    end

    # inheritance tests

    it "SurgicalService instance has the correct type" do
      expect(surgical_service).to be_a(Healthcare::SurgicalService)
    end

    it "surgical_service instance is a Comparable" do
      expect(surgical_service).to be_a(Comparable)
    end

    it "SurgicalService instance is an Object and a BasicObject" do
      expect(surgical_service).to be_a(Object)
      expect(surgical_service).to be_a(BasicObject)
    end

    # SurgicalService specific method tests

    it "initialize method of SurgicalService does not respond" do
      expect(surgical_service).not_to respond_to(:initialize)
    end

    it "initialize method of SurgicalService is private" do
      expect { surgical_service.initialize }.to raise_error(NoMethodError)
    end

    it "getter method id of SurgicalService responds correctly" do
      expect(surgical_service).to respond_to(:id)
    end

    it "getter method id of SurgicalService has the correct type" do
      expect(surgical_service.id).to be_a(Integer)
    end

    it "getter method id of SurgicalService correct values" do
      expect(surgical_service.id).to eq(1)
    end

    it "setter method id of SurgicalService does not exist" do
      expect { surgical_service.id = 2 }.to raise_error(NoMethodError)
    end

    it "getter method name of SurgicalService responds correctly" do
      expect(surgical_service).to respond_to(:name)
    end

    it "getter method name of SurgicalService has the correct type" do
      expect(surgical_service.name).to be_a(String)
    end

    it "getter method name of SurgicalService correct values" do
      expect(surgical_service.name).to eq("name")
    end

    it "setter method name of SurgicalService does not exist" do
      expect { surgical_service.name = "name_" }.to raise_error(NoMethodError)
    end

    it "getter method operating rooms of SurgicalService responds correctly" do
      expect(surgical_service).to respond_to(:operating_rooms)
    end

    it "getter method operating rooms of SurgicalService has the correct type" do
      expect(surgical_service.operating_rooms).to be_a(Array)
    end

    it "getter method operating rooms of SurgicalService correct values" do
      expect(surgical_service.operating_rooms).to eq([])
    end

    it "setter method operating rooms of SurgicalService does not exist" do
      expect { surgical_service.operating_rooms = [] }.to raise_error(NoMethodError)
    end

    it "getter method staff of SurgicalService responds correctly" do
      expect(surgical_service).to respond_to(:staff)
    end

    it "getter method staff of SurgicalService has the correct type" do
      expect(surgical_service.staff).to be_a(Array)
    end

    it "getter method staff of SurgicalService correct values" do
      expect(surgical_service.staff).to eq([])
    end

    it "setter method staff of SurgicalService does not exist" do
      expect { surgical_service.staff = [] }.to raise_error(NoMethodError)
    end

    it "getter method price of SurgicalService responds correctly" do
      expect(surgical_service).to respond_to(:price)
    end

    it "getter method price of SurgicalService has the correct type" do
      expect(surgical_service.price).to be_a(Float)
    end

    it "getter method price of SurgicalService correct values" do
      expect(surgical_service.price).to eq(1.0)
    end

    it "setter method price of SurgicalService does not exist" do
      expect { surgical_service.price = 2.0 }.to raise_error(NoMethodError)
    end

    it "method to_s of SurgicalService responds correctly" do
      expect(surgical_service).to respond_to(:to_s)
    end

    it "method to_s of SurgicalService has the correct type" do
      expect(surgical_service.to_s).to be_a(String)
    end

    it "method to_s of SurgicalService correct values" do
      expect(surgical_service.to_s).to eq("name")
    end

    # Equality tests

    operating_room = Healthcare::OperatingRoom.new(1, "name", "status", [])
    staff = Healthcare::Staff.new(1, "name", "shift")
    surgical_service_ = Healthcare::SurgicalService.new(2, "", [operating_room], [staff], 2.0)

    it "equality of values" do
      expect(surgical_service == surgical_service).to eq(true)
      expect(surgical_service_ == surgical_service_).to eq(true)
    end

    it "equality of values and class" do
      expect(surgical_service.eql?(surgical_service)).to eq(true)
      expect(surgical_service_.eql?(surgical_service_)).to eq(true)
    end

    it "equality of objects" do
      expect(surgical_service.equal?(surgical_service)).to eq(true)
      expect(surgical_service_.equal?(surgical_service_)).to eq(true)
    end

    it "inequality of values" do
      expect(surgical_service == surgical_service_).to eq(false)
      expect(surgical_service_ == surgical_service).to eq(false)
    end

    it "inequality with another class" do
      expect(surgical_service == "").to eq(false)
      expect(surgical_service_ == "").to eq(false)
    end

    it "inequality of values or class" do
      expect(surgical_service.eql?(surgical_service_)).to eq(false)
      expect(surgical_service_.eql?(surgical_service)).to eq(false)
    end

    it "inequality of objects" do
      expect(surgical_service.equal?(surgical_service_)).to eq(false)
      expect(surgical_service_.equal?(surgical_service)).to eq(false)
    end

    # Pruebas Comparable

    it "method <=> of SurgicalService responds correctly" do
      expect(surgical_service).to respond_to(:<=>)
    end

    it "SurgicalService <=>: smaller values and smaller or equal values" do
      expect(surgical_service < surgical_service_).to eq(true)
      expect(surgical_service <= surgical_service_).to eq(true)

      expect(surgical_service <= surgical_service).to eq(true)
      expect(surgical_service_ <= surgical_service_).to eq(true)
    end

    it "SurgicalService <=>: greater values and greater or equal values" do
      expect(surgical_service_ > surgical_service).to eq(true)
      expect(surgical_service_ >= surgical_service).to eq(true)

      expect(surgical_service >= surgical_service).to eq(true)
      expect(surgical_service_ >= surgical_service_).to eq(true)
    end

    it "SurgicalService <=>: values in between" do
      surgical_service__ = Healthcare::SurgicalService.new(3, "", [], [], 3.0)
      expect(surgical_service_.between?(surgical_service, surgical_service__)).to eq(true)
    end

    it "SurgicalService <=>" do
      expect(surgical_service <=> surgical_service_).to eq(-1)

      expect(surgical_service <=> surgical_service).to eq(0)
      expect(surgical_service <=> surgical_service).to eq(0)

      expect(surgical_service_ <=> surgical_service).to eq(1)

      expect(surgical_service <=> "").to eq(nil)
    end

    # additional method tests for SurgicalService

    it "method + of SurgicalService responds correctly" do
      expect(surgical_service).to respond_to(:+)
    end

    it "method + of SurgicalService has the correct type" do
      expect(surgical_service + surgical_service).to be_a(Healthcare::SurgicalService)
    end

    it "method + of SurgicalService correct values" do
      sq = surgical_service.dup
      surgical_service__ = Healthcare::SurgicalService.new(
        sq.id, sq.name + " and " + sq.name, sq.operating_rooms + sq.operating_rooms, sq.staff + sq.staff, sq.price + sq.price)
      expect(surgical_service + surgical_service).to eq(surgical_service__)
    end

    it "method operating_room_count of SurgicalService responds correctly" do
      expect(surgical_service).to respond_to(:operating_room_count)
    end

    it "method operating_room_count of SurgicalService has the correct type" do
      expect(surgical_service.operating_room_count).to be_a(Integer)
    end

    it "method operating_room_count of SurgicalService correct values" do
      expect(surgical_service.operating_room_count).to eq(0)

      expect(surgical_service_.operating_room_count).to eq(1)
    end

    it "method operating_room_statuses of SurgicalService responds correctly" do
      expect(surgical_service).to respond_to(:operating_room_statuses)
    end

    it "method operating_room_statuses of SurgicalService has the correct type" do
      expect(surgical_service.operating_room_statuses).to be_a(Array)
    end

    it "method operating_room_statuses of SurgicalService correct values" do
      expect(surgical_service.operating_room_statuses).to eq([])

      expect(surgical_service_.operating_room_statuses).to eq(["status"])
    end

    it "method staff_count of SurgicalService responds correctly" do
      expect(surgical_service).to respond_to(:staff_count)
    end

    it "method staff_count of SurgicalService has the correct type" do
      expect(surgical_service.staff_count).to be_a(Integer)
    end

    it "method staff_count of SurgicalService correct values" do
      expect(surgical_service.staff_count).to eq(0)

      expect(surgical_service_.staff_count).to eq(1)
    end

    it "method shift_staff_count of SurgicalService responds correctly" do
      expect(surgical_service).to respond_to(:shift_staff_count)
    end

    it "method shift_staff_count of SurgicalService has the correct type" do
      expect(surgical_service.shift_staff_count("")).to be_a(Integer)
    end

    it "method shift_staff_count of SurgicalService correct values" do
      expect(surgical_service.shift_staff_count("")).to eq(0)
    end    

    # indicator tests

    it "method staff_per_operating_room of SurgicalService responds correctly" do
      expect(surgical_service_).to respond_to(:staff_per_operating_room)
    end

    it "method staff_per_operating_room of SurgicalService has the correct type" do
      expect(surgical_service_.staff_per_operating_room).to be_a(Float)
    end

    it "method staff_per_operating_room of SurgicalService correct values" do
      expect(surgical_service_.staff_per_operating_room).to eq(1.0)
    end    

    it "method price_per_operating_room of SurgicalService responds correctly" do
      expect(surgical_service_).to respond_to(:price_per_operating_room)
    end

    it "method price_per_operating_room of SurgicalService has the correct type" do
      expect(surgical_service_.price_per_operating_room).to be_a(Float)
    end

    it "method price_per_operating_room of SurgicalService correct values" do
      expect(surgical_service_.price_per_operating_room).to eq(2.0)
    end    

    it "method price_per_staff of SurgicalService responds correctly" do
      expect(surgical_service_).to respond_to(:price_per_staff)
    end

    it "method price_per_staff of SurgicalService has the correct type" do
      expect(surgical_service_.price_per_staff).to be_a(Float)
    end

    it "method price_per_staff of SurgicalService correct values" do
      expect(surgical_service_.price_per_staff).to eq(2.0)
    end    
  end
end