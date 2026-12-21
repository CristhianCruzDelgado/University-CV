# frozen_string_literal: true

RSpec.describe Healthcare do

  #
  # Class tests
  #

  it "exists class" do
    expect(Healthcare::MajorSurgery).to be_a(Class)
    expect(Healthcare::MinorSurgery).to be_a(Class)

    # Class inheritance tests
    expect(Class.superclass).to eq(Module)
    expect(Module.superclass).to eq(Object)
    expect(Object.superclass).to eq(BasicObject)
    # Every class defined by the programmer is a class, every class is a module,
    # every module is an object and every object is a basic object
  end

  major_surgery_1 = Healthcare::MajorSurgery.new(1, "major surgery 1", [], [], 14, "advanced general anesthesia systems 1", "multiparameter monitors 1", "resuscitation equipment 1", "mechanical ventilators 1")
  minor_surgery_1 = Healthcare::MinorSurgery.new(1, "minor surgery 1", [], [], 14, "local anesthesia systems 1", "simple monitors 1")

  it "instance of class" do
    expect(major_surgery_1).to be_instance_of(Healthcare::MajorSurgery)
    expect(minor_surgery_1).to be_instance_of(Healthcare::MinorSurgery)

    # Pruebas of inheritance
    expect(major_surgery_1).to be_a(Healthcare::MajorSurgery) # be_kind_of
    expect(minor_surgery_1).to be_a(Healthcare::MinorSurgery) # be_kind_of
  end

  #
  # Getter method tests
  #

  surgical_service_1 = Healthcare::SurgicalService.new(1, "surgical service 1", [], [], 15)

  it "SurgicalService has getter of price" do
    expect(surgical_service_1).to respond_to(:price)
    expect(surgical_service_1.price).to eq(15)
  end

  it "MajorSurgery has getter of advanced_general_anesthesia_systems" do
    expect(major_surgery_1).to respond_to(:advanced_general_anesthesia_systems)
    expect(major_surgery_1.advanced_general_anesthesia_systems).to eq("advanced general anesthesia systems 1")
  end

  it "MajorSurgery has getter of multiparameter_monitors" do
    expect(major_surgery_1).to respond_to(:multiparameter_monitors)
    expect(major_surgery_1.multiparameter_monitors).to eq("multiparameter monitors 1")
  end

  it "MajorSurgery has getter of resuscitation_equipment" do
    expect(major_surgery_1).to respond_to(:resuscitation_equipment)
    expect(major_surgery_1.resuscitation_equipment).to eq("resuscitation equipment 1")
  end

  it "MajorSurgery has getter of mechanical_ventilators" do
    expect(major_surgery_1).to respond_to(:mechanical_ventilators)
    expect(major_surgery_1.mechanical_ventilators).to eq("mechanical ventilators 1")
  end

  it "MinorSurgery has getter of local_anesthesia_systems" do
    expect(minor_surgery_1).to respond_to(:local_anesthesia_systems)
    expect(minor_surgery_1.local_anesthesia_systems).to eq("local anesthesia systems 1")
  end

  it "MinorSurgery has getter of simple_monitors" do
    expect(minor_surgery_1).to respond_to(:simple_monitors)
    expect(minor_surgery_1.simple_monitors).to eq("simple monitors 1")
  end

  #
  # to_s method tests
  #

  it "SurgicalService, MajorSurgery and MinorSurgery has method to_s" do
    # Here to_s overrides the to_s of Object
    expect(surgical_service_1).to respond_to(:to_s)
    expect(surgical_service_1.to_s).to be_a(String)
    # Here to_s overrides the to_s of SurgicalService
    expect(major_surgery_1).to respond_to(:to_s)
    expect(major_surgery_1.to_s).to be_a(String)
    expect(minor_surgery_1).to respond_to(:to_s)
    expect(minor_surgery_1.to_s).to be_a(String)

    # String inheritance tests
    expect(String).to be_a(Class)
    expect(String.superclass).to eq(Object)
    expect(Object.superclass).to eq(BasicObject)
  end

  #
  # Tests of the operating_room_count, operating_room_statuses, staff_count and shift_staff_count methods
  #

  it "SurgicalService, MajorSurgery and MinorSurgery has method operating_room_count" do
    expect(surgical_service_1).to respond_to(:operating_room_count)
    expect(surgical_service_1.operating_room_count).to be_a(Integer)
    expect(surgical_service_1.operating_room_count).to eq(0)
    # Here the method operating_room_count is looked up until it is found in SurgicalService
    expect(major_surgery_1).to respond_to(:operating_room_count)
    expect(major_surgery_1.operating_room_count).to be_a(Integer)
    expect(major_surgery_1.operating_room_count).to eq(0)
    expect(minor_surgery_1).to respond_to(:operating_room_count)
    expect(minor_surgery_1.operating_room_count).to be_a(Integer)
    expect(minor_surgery_1.operating_room_count).to eq(0)

    # Integer inheritance tests
    expect(Integer).to be_a(Class)
    expect(Integer.superclass).to eq(Numeric)
    expect(Numeric).to be_a(Class)
    expect(Numeric.superclass).to eq(Object)
    expect(Object.superclass).to eq(BasicObject)
  end
    
  it "SurgicalService, MajorSurgery and MinorSurgery has method operating_room_statuses" do
    expect(surgical_service_1).to respond_to(:operating_room_statuses)
    expect(surgical_service_1.operating_room_statuses).to be_a(Array)
    expect(surgical_service_1.operating_room_statuses).to eq([])
    # Here the method operating_room_statuses is looked up until it is found in SurgicalService
    expect(major_surgery_1).to respond_to(:operating_room_statuses)
    expect(major_surgery_1.operating_room_statuses).to be_a(Array)
    expect(major_surgery_1.operating_room_statuses).to eq([])
    expect(minor_surgery_1).to respond_to(:operating_room_statuses)
    expect(minor_surgery_1.operating_room_statuses).to be_a(Array)
    expect(minor_surgery_1.operating_room_statuses).to eq([])

    # Array inheritance tests
    expect(Array).to be_a(Class)
    expect(Array.superclass).to eq(Object)
    expect(Object.superclass).to eq(BasicObject)
  end

  it "SurgicalService, MajorSurgery and MinorSurgery has method staff_count" do
    expect(surgical_service_1).to respond_to(:staff_count)
    expect(surgical_service_1.staff_count).to be_a(Integer)
    expect(surgical_service_1.staff_count).to eq(0)
    # Here the method staff_count is looked up until it is found in SurgicalService
    expect(major_surgery_1).to respond_to(:staff_count)
    expect(major_surgery_1.staff_count).to be_a(Integer)
    expect(major_surgery_1.staff_count).to eq(0)
    expect(minor_surgery_1).to respond_to(:staff_count)
    expect(minor_surgery_1.staff_count).to be_a(Integer)
    expect(minor_surgery_1.staff_count).to eq(0)
  end

  it "SurgicalService, MajorSurgery and MinorSurgery has method shift_staff_count" do
    expect(surgical_service_1).to respond_to(:shift_staff_count)
    expect(surgical_service_1.shift_staff_count("shift 1")).to be_a(Integer)
    expect(surgical_service_1.shift_staff_count("shift 1")).to eq(0)
    # Here the method shift_staff_count is looked up until it is found in SurgicalService
    expect(major_surgery_1).to respond_to(:shift_staff_count)
    expect(major_surgery_1.shift_staff_count("shift 1")).to be_a(Integer)
    expect(major_surgery_1.shift_staff_count("shift 1")).to eq(0)
    expect(minor_surgery_1).to respond_to(:shift_staff_count)
    expect(minor_surgery_1.shift_staff_count("shift 1")).to be_a(Integer)
    expect(minor_surgery_1.shift_staff_count("shift 1")).to eq(0)
  end

  #
  # SurgicalService comparable tests
  #

  surgical_service_2 = Healthcare::SurgicalService.new(2, "surgical service 2", [], [], 13)

  it "SurgicalService <=> return true for objects with less value" do
    expect(surgical_service_2 < surgical_service_1).to be true
    expect(major_surgery_1 < surgical_service_1).to be true
    expect(minor_surgery_1 < surgical_service_1).to be true
    expect(surgical_service_2 <= surgical_service_1).to be true
    expect(major_surgery_1 <= surgical_service_1).to be true
    expect(minor_surgery_1 <= surgical_service_1).to be true
  end

  it "SurgicalService <=> return true for objects with more value" do
    expect(surgical_service_1 > surgical_service_2).to be true
    expect(surgical_service_1 > major_surgery_1).to be true
    expect(surgical_service_1 > minor_surgery_1).to be true
    expect(surgical_service_1 >= surgical_service_2).to be true
    expect(surgical_service_1 >= major_surgery_1).to be true
    expect(surgical_service_1 >= minor_surgery_1).to be true
  end

  it "SurgicalService <=> return true for objects with same value" do
    expect(major_surgery_1 == minor_surgery_1)
    expect(major_surgery_1 <= minor_surgery_1)
    expect(major_surgery_1 >= minor_surgery_1)
  end

  it "SurgicalService <=> return true for objects between values" do
    expect(major_surgery_1.between?(surgical_service_2, surgical_service_1)).to be true
    expect(minor_surgery_1.between?(surgical_service_2, surgical_service_1)).to be true
  end

  it "SurgicalService <=> return integer or nil" do
    expect(major_surgery_1 <=> minor_surgery_1).to eq(0)
    expect(surgical_service_2 <=> surgical_service_1).to eq(-1)
    expect(surgical_service_1 <=> surgical_service_2).to eq(1)
    expect(surgical_service_1 <=> 1).to be_nil
  end

  #
  # OperatingRoom comparable tests
  #

  operating_room_1 = Healthcare::OperatingRoom.new(1, "status 1", [])
  functional_1 = Healthcare::Functional.new(2, "status 1", [], "Grade A")
  biosafety_1 = Healthcare::Biosafety.new(3, "status 1", [], "ISO 5")

  it "OperatingRoom <=> return true for objects with less value" do
    expect(operating_room_1 < functional_1).to be true
    expect(operating_room_1 < biosafety_1).to be true
    expect(functional_1 < biosafety_1).to be true
    expect(operating_room_1 <= functional_1).to be true
    expect(operating_room_1 <= biosafety_1).to be true
    expect(functional_1 <= biosafety_1).to be true
  end

  it "OperatingRoom <=> return true for objects with more value" do
    expect(biosafety_1 > functional_1).to be true
    expect(biosafety_1 > operating_room_1).to be true
    expect(functional_1 > operating_room_1).to be true
    expect(biosafety_1 >= functional_1).to be true
    expect(biosafety_1 >= operating_room_1).to be true
    expect(functional_1 >= operating_room_1).to be true
  end

  it "OperatingRoom <=> return true for objects with same value" do
    expect(operating_room_1 == operating_room_1)
    expect(operating_room_1 <= operating_room_1)
    expect(operating_room_1 >= operating_room_1)
  end

  it "OperatingRoom <=> return true for objects between values" do
    expect(functional_1.between?(operating_room_1, biosafety_1)).to be true
  end

  it "OperatingRoom <=> return integer or nil" do
    expect(operating_room_1 <=> operating_room_1).to eq(0)
    expect(operating_room_1 <=> biosafety_1).to eq(-1)
    expect(biosafety_1 <=> operating_room_1).to eq(1)
    expect(functional_1 <=> 1).to be_nil
  end

  #
  # Staff comparable tests
  #

  staff_1 = Healthcare::Staff.new(1, "staff 1", "shift 1")
  assistant_1 = Healthcare::Assistant.new(2, "assistant 1", "shift 1", "surgical technologist")
  other_1 = Healthcare::Other.new(3, "other 1", "shift 1", "resident")

  it "OperatingRoom <=> return true for objects with less value" do
    expect(staff_1 < assistant_1).to be true
    expect(staff_1 < other_1).to be true
    expect(assistant_1 < other_1).to be true
    expect(staff_1 <= assistant_1).to be true
    expect(staff_1 <= other_1).to be true
    expect(assistant_1 <= other_1).to be true
  end

  it "OperatingRoom <=> return true for objects with more value" do
    expect(other_1 > assistant_1).to be true
    expect(other_1 > staff_1).to be true
    expect(assistant_1 > staff_1).to be true
    expect(other_1 >= assistant_1).to be true
    expect(other_1 >= staff_1).to be true
    expect(assistant_1 >= staff_1).to be true
  end

  it "OperatingRoom <=> return true for objects with same value" do
    expect(staff_1 == staff_1)
    expect(staff_1 <= staff_1)
    expect(staff_1 >= staff_1)
  end

  it "OperatingRoom <=> return true for objects between values" do
    expect(assistant_1.between?(staff_1, other_1)).to be true
  end

  it "OperatingRoom <=> return integer or nil" do
    expect(staff_1 <=> staff_1).to eq(0)
    expect(staff_1 <=> other_1).to eq(-1)
    expect(other_1 <=> staff_1).to eq(1)
    expect(assistant_1 <=> 1).to be_nil
  end

  #
  # Tests of the total_operating_room_count and total_staff_count methods
  #

  it "SurgicalService, MajorSurgery and MinorSurgery has method total_operating_room_count" do
    expect(Healthcare).to respond_to(:total_operating_room_count)
    expect(Healthcare.total_operating_room_count([])).to be_a(Integer)
    expect(Healthcare.total_operating_room_count([surgical_service_1, surgical_service_2])).to eq(surgical_service_1.operating_room_count + surgical_service_2.operating_room_count)
    expect(Healthcare.total_operating_room_count([surgical_service_1, surgical_service_2])).to eq(0)
    expect(Healthcare.total_operating_room_count([major_surgery_1, minor_surgery_1])).to eq(major_surgery_1.operating_room_count + minor_surgery_1.operating_room_count)
    expect(Healthcare.total_operating_room_count([major_surgery_1, minor_surgery_1])).to eq(0)
  end

  it "SurgicalService, MajorSurgery and MinorSurgery has method total_staff_count" do
    expect(Healthcare).to respond_to(:total_staff_count)
    expect(Healthcare.total_staff_count([])).to be_a(Integer)
    expect(Healthcare.total_staff_count([surgical_service_1, surgical_service_2])).to eq(surgical_service_1.staff_count + surgical_service_2.staff_count)
    expect(Healthcare.total_staff_count([surgical_service_1, surgical_service_2])).to eq(0)
    expect(Healthcare.total_staff_count([major_surgery_1, minor_surgery_1])).to eq(major_surgery_1.staff_count + minor_surgery_1.staff_count)
    expect(Healthcare.total_staff_count([major_surgery_1, minor_surgery_1])).to eq(0)
  end

  # 
  # Tests for merging surgical services
  #

  it "fuse two SurgicalService objects" do
    surgical_service_1_before_merge = surgical_service_1.dup
    surgical_service_1 + surgical_service_2
    expect(surgical_service_1).to be_a(Healthcare::SurgicalService)
    expect(surgical_service_1.id).to eq(surgical_service_1_before_merge.id)
    expect(surgical_service_1.name).to eq(surgical_service_1_before_merge.name + " and " + surgical_service_2.name)
    expect(surgical_service_1.operating_rooms).to eq(surgical_service_1_before_merge.operating_rooms + surgical_service_2.operating_rooms)
    expect(surgical_service_1.staff).to eq(surgical_service_1_before_merge.staff + surgical_service_2.staff)
    expect(surgical_service_1.price).to eq(surgical_service_1_before_merge.price + surgical_service_2.price)
    surgical_service_1 = surgical_service_1_before_merge.dup
  end

  it "fuse MajorSurgery and MinorSurgery objects" do
    major_surgery_1_before_merge = major_surgery_1.dup
    major_surgery_1 + minor_surgery_1
    expect(major_surgery_1).to be_a(Healthcare::MajorSurgery)
    expect(major_surgery_1.id).to eq(major_surgery_1_before_merge.id)
    expect(major_surgery_1.name).to eq(major_surgery_1_before_merge.name + " and " + minor_surgery_1.name)
    expect(major_surgery_1.operating_rooms).to eq(major_surgery_1_before_merge.operating_rooms + minor_surgery_1.operating_rooms)
    expect(major_surgery_1.staff).to eq(major_surgery_1_before_merge.staff + minor_surgery_1.staff)
    expect(major_surgery_1.price).to eq(major_surgery_1_before_merge.price + minor_surgery_1.price)
    major_surgery_1 = major_surgery_1_before_merge.dup
  end

  it "fuse MinorSurgery and MajorSurgery objects" do
    minor_surgery_1_before_merge = minor_surgery_1.dup
    minor_surgery_1 + major_surgery_1
    expect(minor_surgery_1).to be_a(Healthcare::MinorSurgery)
    expect(minor_surgery_1.id).to eq(minor_surgery_1_before_merge.id)
    expect(minor_surgery_1.name).to eq(minor_surgery_1_before_merge.name + " and " + major_surgery_1.name)
    expect(minor_surgery_1.operating_rooms).to eq(minor_surgery_1_before_merge.operating_rooms + major_surgery_1.operating_rooms)
    expect(minor_surgery_1.staff).to eq(minor_surgery_1_before_merge.staff + major_surgery_1.staff)
    expect(minor_surgery_1.price).to eq(minor_surgery_1_before_merge.price + major_surgery_1.price)
    minor_surgery_1 = minor_surgery_1_before_merge.dup
  end

  it "fuse SurgicalService and MajorSurgery objects" do
    surgical_service_1_before_merge = surgical_service_1.dup
    surgical_service_1 + major_surgery_1
    expect(surgical_service_1).to be_a(Healthcare::SurgicalService)
    expect(surgical_service_1.id).to eq(surgical_service_1_before_merge.id)
    expect(surgical_service_1.name).to eq(surgical_service_1_before_merge.name + " and " + major_surgery_1.name)
    expect(surgical_service_1.operating_rooms).to eq(surgical_service_1_before_merge.operating_rooms + major_surgery_1.operating_rooms)
    expect(surgical_service_1.staff).to eq(surgical_service_1_before_merge.staff + major_surgery_1.staff)
    expect(surgical_service_1.price).to eq(surgical_service_1_before_merge.price + major_surgery_1.price)
    surgical_service_1 = surgical_service_1_before_merge.dup
  end

  it "fuse SurgicalService and MinorSurgery objects" do
    surgical_service_1_before_merge = surgical_service_1.dup
    surgical_service_1 + minor_surgery_1
    expect(surgical_service_1).to be_a(Healthcare::SurgicalService)
    expect(surgical_service_1.id).to eq(surgical_service_1_before_merge.id)
    expect(surgical_service_1.name).to eq(surgical_service_1_before_merge.name + " and " + minor_surgery_1.name)
    expect(surgical_service_1.operating_rooms).to eq(surgical_service_1_before_merge.operating_rooms + minor_surgery_1.operating_rooms)
    expect(surgical_service_1.staff).to eq(surgical_service_1_before_merge.staff + minor_surgery_1.staff)
    expect(surgical_service_1.price).to eq(surgical_service_1_before_merge.price + minor_surgery_1.price)
    surgical_service_1 = surgical_service_1_before_merge.dup
  end

  #
  # Inheritance and polymorphism tests for SurgicalService
  #

  it "MajorSurgery and MinorSurgery inherits from SurgicalService" do
    expect(Healthcare::MajorSurgery.superclass).to eq(Healthcare::SurgicalService)
    expect(Healthcare::MinorSurgery.superclass).to eq(Healthcare::SurgicalService)
  end

  it "instance SurgicalService class" do
    expect(major_surgery_1).to be_a(Healthcare::SurgicalService) # be_kind_of
    expect(minor_surgery_1).to be_a(Healthcare::SurgicalService) # be_kind_of
  end

  it "MajorSurgery and MinorSurgery has getter of id" do
    expect(major_surgery_1).to respond_to(:id)
    expect(major_surgery_1.id).to eq(1)
    expect(minor_surgery_1).to respond_to(:id)
    expect(minor_surgery_1.id).to eq(1)
  end

  it "MajorSurgery and MinorSurgery has getter of name" do
    expect(major_surgery_1).to respond_to(:name)
    expect(major_surgery_1.name).to eq("major surgery 1")
    expect(minor_surgery_1).to respond_to(:name)
    expect(minor_surgery_1.name).to eq("minor surgery 1")
  end

  it "MajorSurgery and MinorSurgery has getter of operating rooms" do
    expect(major_surgery_1).to respond_to(:operating_rooms)
    expect(major_surgery_1.operating_rooms).to eq([])
    expect(minor_surgery_1).to respond_to(:operating_rooms)
    expect(minor_surgery_1.operating_rooms).to eq([])
  end

  it "MajorSurgery and MinorSurgery has getter of staff" do
    expect(major_surgery_1).to respond_to(:staff)
    expect(major_surgery_1.staff).to eq([])
    expect(minor_surgery_1).to respond_to(:staff)
    expect(minor_surgery_1.staff).to eq([])
  end

  it "MajorSurgery and MinorSurgery has getter of price" do
    expect(major_surgery_1).to respond_to(:price)
    expect(major_surgery_1.price).to eq(14)
    expect(minor_surgery_1).to respond_to(:price)
    expect(minor_surgery_1.price).to eq(14)
  end
end