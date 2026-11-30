# frozen_string_literal: true

# frozen_string_literal: true

RSpec.describe Healthcare do
  describe "MajorSurgery" do

    # MajorSurgery class tests

    it "class MajorSurgery has the correct type" do
      expect(Healthcare::MajorSurgery).to be_a(Class)
    end

    it "class MajorSurgery is a subclass of SurgicalService" do
      expect(Healthcare::MajorSurgery.superclass).to eq(Healthcare::SurgicalService)
    end

    # MajorSurgery instance tests
    
    it "MajorSurgery instance responds correctly" do
      expect(Healthcare::MajorSurgery).to respond_to(:new)
    end

    it "MajorSurgery instance works correctly" do
      expect { Healthcare::MajorSurgery.new(1, "", [], [], 1.0, 1, 1, 1, 1) }.not_to raise_error
    end

    major_surgery = Healthcare::MajorSurgery.new(1, "name", [], [], 1.0, 1, 1, 1, 1)

    it "MajorSurgery instance is an instance of MajorSurgery" do
      expect(major_surgery).to be_instance_of(Healthcare::MajorSurgery)
    end

    # inheritance tests

    it "MajorSurgery instance has the correct type" do
      expect(major_surgery).to be_a(Healthcare::MajorSurgery)
    end

    it "MajorSurgery instance is a SurgicalService" do
      expect(major_surgery).to be_a(Healthcare::SurgicalService)
    end

    it "major_surgery instance is a Comparable" do
      expect(major_surgery).to be_a(Comparable)
    end

    it "MajorSurgery instance is an Object and a BasicObject" do
      expect(major_surgery).to be_a(Object)
      expect(major_surgery).to be_a(BasicObject)
    end

    # MajorSurgery specific method tests

    it "initialize method of MajorSurgery does not respond" do
      expect(major_surgery).not_to respond_to(:initialize)
    end

    it "initialize method of MajorSurgery is private" do
      expect { major_surgery.initialize }.to raise_error(NoMethodError)
    end

    it "getter method advanced_general_anesthesia_systems of MajorSurgery responds correctly" do
      expect(major_surgery).to respond_to(:advanced_general_anesthesia_systems)
    end

    it "method advanced_general_anesthesia_systems of MajorSurgery has the correct type" do
      expect(major_surgery.advanced_general_anesthesia_systems).to be_a(Integer)
    end

    it "getter method advanced_general_anesthesia_systems of MajorSurgery correct values" do
      expect(major_surgery.advanced_general_anesthesia_systems).to eq(1)
    end    

    it "setter method advanced_general_anesthesia_systems of MajorSurgery does not exist" do
      expect { major_surgery.advanced_general_anesthesia_systems = 2 }.to raise_error(NoMethodError)
    end
    
    it "getter method multiparameter_monitors of MajorSurgery responds correctly" do
      expect(major_surgery).to respond_to(:multiparameter_monitors)
    end

    it "method multiparameter_monitors of MajorSurgery has the correct type" do
      expect(major_surgery.multiparameter_monitors).to be_a(Integer)
    end

    it "getter method multiparameter_monitors of MajorSurgery correct values" do
      expect(major_surgery.multiparameter_monitors).to eq(1)
    end    

    it "setter method multiparameter_monitors of MajorSurgery does not exist" do
      expect { major_surgery.multiparameter_monitors = 2 }.to raise_error(NoMethodError)
    end

    it "getter method resuscitation_equipment of MajorSurgery responds correctly" do
      expect(major_surgery).to respond_to(:resuscitation_equipment)
    end

    it "method resuscitation_equipment of MajorSurgery has the correct type" do
      expect(major_surgery.resuscitation_equipment).to be_a(Integer)
    end

    it "getter method resuscitation_equipment of MajorSurgery correct values" do
      expect(major_surgery.resuscitation_equipment).to eq(1)
    end    

    it "setter method resuscitation_equipment of MajorSurgery does not exist" do
      expect { major_surgery.resuscitation_equipment = 2 }.to raise_error(NoMethodError)
    end

    it "getter method mechanical_ventilators of MajorSurgery responds correctly" do
      expect(major_surgery).to respond_to(:mechanical_ventilators)
    end

    it "method mechanical_ventilators of MajorSurgery has the correct type" do
      expect(major_surgery.mechanical_ventilators).to be_a(Integer)
    end

    it "getter method mechanical_ventilators of MajorSurgery correct values" do
      expect(major_surgery.mechanical_ventilators).to eq(1)
    end    

    it "setter method mechanical_ventilators of MajorSurgery does not exist" do
      expect { major_surgery.mechanical_ventilators = 2 }.to raise_error(NoMethodError)
    end

    it "method to_s of MajorSurgery responds correctly" do
      expect(major_surgery).to respond_to(:to_s)
    end

    it "method to_s of MajorSurgery has the correct type" do
      expect(major_surgery.to_s).to be_a(String)
    end

    it "method to_s of MajorSurgery correct values" do
      expect(major_surgery.to_s).to eq("name")
    end

    # polymorphism tests

    it "getter method id of SurgicalService responds correctly" do
      expect(major_surgery).to respond_to(:id)
    end

    it "getter method name of SurgicalService responds correctly" do
      expect(major_surgery).to respond_to(:name)
    end

    it "getter method operating rooms of SurgicalService responds correctly" do
      expect(major_surgery).to respond_to(:operating_rooms)
    end

    it "getter method staff of SurgicalService responds correctly" do
      expect(major_surgery).to respond_to(:staff)
    end

    it "getter method price of SurgicalService responds correctly" do
      expect(major_surgery).to respond_to(:price)
    end

    it "method operating_room_count of SurgicalService responds correctly" do
      expect(major_surgery).to respond_to(:operating_room_count)
    end

    it "method operating_room_statuses of SurgicalService responds correctly" do
      expect(major_surgery).to respond_to(:operating_room_statuses)
    end

    it "method staff_count of SurgicalService responds correctly" do
      expect(major_surgery).to respond_to(:staff_count)
    end

    it "method shift_staff_count of SurgicalService responds correctly" do
      expect(major_surgery).to respond_to(:shift_staff_count)
    end

    # Equality tests

    major_surgery_ = Healthcare::MajorSurgery.new(2, "", [], [], 2.0, 1, 1, 1, 1)

    it "equality of values" do
      expect(major_surgery == major_surgery).to eq(true)
      expect(major_surgery_ == major_surgery_).to eq(true)
    end

    it "equality of values and class" do
      expect(major_surgery.eql?(major_surgery)).to eq(true)
      expect(major_surgery_.eql?(major_surgery_)).to eq(true)
    end

    it "equality of objects" do
      expect(major_surgery.equal?(major_surgery)).to eq(true)
      expect(major_surgery_.equal?(major_surgery_)).to eq(true)
    end

    it "inequality of values" do
      expect(major_surgery == major_surgery_).to eq(false)
      expect(major_surgery_ == major_surgery).to eq(false)
    end

    it "inequality with another class" do
      expect(major_surgery == "").to eq(false)
      expect(major_surgery_ == "").to eq(false)
    end

    it "inequality of values or class" do
      expect(major_surgery.eql?(major_surgery_)).to eq(false)
      expect(major_surgery_.eql?(major_surgery)).to eq(false)
    end

    it "inequality of objects" do
      expect(major_surgery.equal?(major_surgery_)).to eq(false)
      expect(major_surgery_.equal?(major_surgery)).to eq(false)
    end

    # Pruebas Comparable

    it "method <=> of SurgicalService responds correctly" do
      expect(major_surgery).to respond_to(:<=>)
    end

    it "MajorSurgery <=>: smaller values and smaller or equal values" do
      expect(major_surgery < major_surgery_).to eq(true)
      expect(major_surgery <= major_surgery_).to eq(true)

      expect(major_surgery <= major_surgery).to eq(true)
      expect(major_surgery_ <= major_surgery_).to eq(true)
    end

    it "MajorSurgery <=>: greater values and greater or equal values" do
      expect(major_surgery_ > major_surgery).to eq(true)
      expect(major_surgery_ >= major_surgery).to eq(true)

      expect(major_surgery >= major_surgery).to eq(true)
      expect(major_surgery_ >= major_surgery_).to eq(true)
    end

    it "MajorSurgery <=>: values in between" do
      major_surgery__ = Healthcare::MajorSurgery.new(3, "", [], [], 3.0, 1, 1, 1, 1)
      expect(major_surgery_.between?(major_surgery, major_surgery__)).to eq(true)
    end

    it "MajorSurgery <=>" do
      expect(major_surgery <=> major_surgery_).to eq(-1)

      expect(major_surgery <=> major_surgery).to eq(0)
      expect(major_surgery <=> major_surgery).to eq(0)

      expect(major_surgery_ <=> major_surgery).to eq(1)

      expect(major_surgery <=> "").to eq(nil)
    end

    # Additional method tests for MajorSurgery

    it "method + of MajorSurgery responds correctly" do
      expect(major_surgery).to respond_to(:+)
    end

    it "method + of MajorSurgery has the correct type" do
      expect(major_surgery + major_surgery).to be_a(Healthcare::MajorSurgery)
    end

    it "method + of MajorSurgery correct values" do
      mjr = major_surgery.dup
      major_surgery___ = Healthcare::MajorSurgery.new(
        mjr.id, mjr.name + " and " + mjr.name, mjr.operating_rooms + mjr.operating_rooms, mjr.staff + mjr.staff, mjr.price + mjr.price,
        mjr.advanced_general_anesthesia_systems * 2, mjr.multiparameter_monitors * 2, mjr.resuscitation_equipment * 2, mjr.mechanical_ventilators * 2)
      expect(major_surgery + major_surgery).to eq(major_surgery___)
    end
  end
end