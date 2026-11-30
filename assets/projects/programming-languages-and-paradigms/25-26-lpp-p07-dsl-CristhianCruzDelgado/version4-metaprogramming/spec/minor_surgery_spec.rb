# frozen_string_literal: true

# frozen_string_literal: true

RSpec.describe Healthcare do
  describe "MinorSurgery" do

    # MinorSurgery class tests

    it "class MinorSurgery has the correct type" do
      expect(Healthcare::MinorSurgery).to be_a(Class)
    end

    it "class MinorSurgery is a subclass of SurgicalService" do
      expect(Healthcare::MinorSurgery.superclass).to eq(Healthcare::SurgicalService)
    end

    # MinorSurgery instance tests
    
    it "MinorSurgery instance responds correctly" do
      expect(Healthcare::MinorSurgery).to respond_to(:new)
    end

    it "MinorSurgery instance works correctly" do
      expect { Healthcare::MinorSurgery.new(1, "", [], [], 1.0, 1, 1) }.not_to raise_error
    end

    minor_surgery = Healthcare::MinorSurgery.new(1, "name", [], [], 1.0, 1, 1)

    it "MinorSurgery instance is an instance of MinorSurgery" do
      expect(minor_surgery).to be_instance_of(Healthcare::MinorSurgery)
    end

    # inheritance tests

    it "MinorSurgery instance has the correct type" do
      expect(minor_surgery).to be_a(Healthcare::MinorSurgery)
    end

    it "MinorSurgery instance is a SurgicalService" do
      expect(minor_surgery).to be_a(Healthcare::SurgicalService)
    end

    it "minor_surgery instance is a Comparable" do
      expect(minor_surgery).to be_a(Comparable)
    end

    it "MinorSurgery instance is an Object and a BasicObject" do
      expect(minor_surgery).to be_a(Object)
      expect(minor_surgery).to be_a(BasicObject)
    end

    # MinorSurgery specific method tests

    it "initialize method of MinorSurgery does not respond" do
      expect(minor_surgery).not_to respond_to(:initialize)
    end

    it "initialize method of MinorSurgery is private" do
      expect { minor_surgery.initialize }.to raise_error(NoMethodError)
    end

    it "getter method local_anesthesia_systems of MinorSurgery responds correctly" do
      expect(minor_surgery).to respond_to(:local_anesthesia_systems)
    end

    it "method local_anesthesia_systems of MinorSurgery has the correct type" do
      expect(minor_surgery.local_anesthesia_systems).to be_a(Integer)
    end

    it "getter method local_anesthesia_systems of MinorSurgery correct values" do
      expect(minor_surgery.local_anesthesia_systems).to eq(1)
    end    

    it "setter method local_anesthesia_systems of MinorSurgery does not exist" do
      expect { minor_surgery.local_anesthesia_systems = 2 }.to raise_error(NoMethodError)
    end

    it "getter method simple_monitors of MinorSurgery responds correctly" do
      expect(minor_surgery).to respond_to(:simple_monitors)
    end

    it "method simple_monitors of MinorSurgery has the correct type" do
      expect(minor_surgery.simple_monitors).to be_a(Integer)
    end

    it "getter method simple_monitors of MinorSurgery correct values" do
      expect(minor_surgery.simple_monitors).to eq(1)
    end    

    it "setter method simple_monitors of Staff does not exist" do
      expect { minor_surgery.simple_monitors = 2 }.to raise_error(NoMethodError)
    end

    it "method to_s of MinorSurgery responds correctly" do
      expect(minor_surgery).to respond_to(:to_s)
    end

    it "method to_s of MinorSurgery has the correct type" do
      expect(minor_surgery.to_s).to be_a(String)
    end

    it "method to_s of MinorSurgery correct values" do
      expect(minor_surgery.to_s).to eq("name")
    end

    # polymorphism tests

    it "getter method id of SurgicalService responds correctly" do
      expect(minor_surgery).to respond_to(:id)
    end

    it "getter method name of SurgicalService responds correctly" do
      expect(minor_surgery).to respond_to(:name)
    end

    it "getter method operating rooms of SurgicalService responds correctly" do
      expect(minor_surgery).to respond_to(:operating_rooms)
    end

    it "getter method staff of SurgicalService responds correctly" do
      expect(minor_surgery).to respond_to(:staff)
    end

    it "getter method price of SurgicalService responds correctly" do
      expect(minor_surgery).to respond_to(:price)
    end

    it "method operating_room_count of SurgicalService responds correctly" do
      expect(minor_surgery).to respond_to(:operating_room_count)
    end

    it "method operating_room_statuses of SurgicalService responds correctly" do
      expect(minor_surgery).to respond_to(:operating_room_statuses)
    end

    it "method staff_count of SurgicalService responds correctly" do
      expect(minor_surgery).to respond_to(:staff_count)
    end

    it "method shift_staff_count of SurgicalService responds correctly" do
      expect(minor_surgery).to respond_to(:shift_staff_count)
    end

    # Equality tests

    minor_surgery_ = Healthcare::MinorSurgery.new(2, "", [], [], 2.0, 1, 1)

    it "equality of values" do
      expect(minor_surgery == minor_surgery).to eq(true)
      expect(minor_surgery_ == minor_surgery_).to eq(true)
    end

    it "equality of values and class" do
      expect(minor_surgery.eql?(minor_surgery)).to eq(true)
      expect(minor_surgery_.eql?(minor_surgery_)).to eq(true)
    end

    it "equality of objects" do
      expect(minor_surgery.equal?(minor_surgery)).to eq(true)
      expect(minor_surgery_.equal?(minor_surgery_)).to eq(true)
    end

    it "inequality of values" do
      expect(minor_surgery == minor_surgery_).to eq(false)
      expect(minor_surgery_ == minor_surgery).to eq(false)
    end

    it "inequality with another class" do
      expect(minor_surgery == "").to eq(false)
      expect(minor_surgery_ == "").to eq(false)
    end

    it "inequality of values or class" do
      expect(minor_surgery.eql?(minor_surgery_)).to eq(false)
      expect(minor_surgery_.eql?(minor_surgery)).to eq(false)
    end

    it "inequality of objects" do
      expect(minor_surgery.equal?(minor_surgery_)).to eq(false)
      expect(minor_surgery_.equal?(minor_surgery)).to eq(false)
    end

    # Pruebas Comparable

    it "method <=> of SurgicalService responds correctly" do
      expect(minor_surgery).to respond_to(:<=>)
    end

    it "MinorSurgery <=>: smaller values and smaller or equal values" do
      expect(minor_surgery < minor_surgery_).to eq(true)
      expect(minor_surgery <= minor_surgery_).to eq(true)

      expect(minor_surgery <= minor_surgery).to eq(true)
      expect(minor_surgery_ <= minor_surgery_).to eq(true)
    end

    it "MinorSurgery <=>: greater values and greater or equal values" do
      expect(minor_surgery_ > minor_surgery).to eq(true)
      expect(minor_surgery_ >= minor_surgery).to eq(true)

      expect(minor_surgery >= minor_surgery).to eq(true)
      expect(minor_surgery_ >= minor_surgery_).to eq(true)
    end

    it "MinorSurgery <=>: values in between" do
      minor_surgery__ = Healthcare::MinorSurgery.new(3, "", [], [], 3.0, 1, 1)
      expect(minor_surgery_.between?(minor_surgery, minor_surgery__)).to eq(true)
    end

    it "MinorSurgery <=>" do
      expect(minor_surgery <=> minor_surgery_).to eq(-1)

      expect(minor_surgery <=> minor_surgery).to eq(0)
      expect(minor_surgery <=> minor_surgery).to eq(0)

      expect(minor_surgery_ <=> minor_surgery).to eq(1)

      expect(minor_surgery <=> "").to eq(nil)
    end

    # additional method tests for MinorSurgery
    it "method + of MinorSurgery responds correctly" do
      expect(minor_surgery).to respond_to(:+)
    end

    it "method + of MinorSurgery has the correct type" do
      expect(minor_surgery + minor_surgery).to be_a(Healthcare::MinorSurgery)
    end

    it "method + of MinorSurgery correct values" do
      msr = minor_surgery.dup
      minor_surgery___ = Healthcare::MinorSurgery.new(
        msr.id, msr.name + " and " + msr.name, msr.operating_rooms + msr.operating_rooms, msr.staff + msr.staff, msr.price + msr.price,
        msr.local_anesthesia_systems * 2, msr.simple_monitors * 2)
      expect(minor_surgery + minor_surgery).to eq(minor_surgery___)
    end
  end
end