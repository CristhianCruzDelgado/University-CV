# frozen_string_literal: true

RSpec.describe Healthcare do

  #
  # Version and constants tests
  #

  it "has a version number" do
    expect(Healthcare::VERSION).not_to be nil
  end

  it "has constant OUTPATIENT_CARE" do
    expect(Healthcare.const_defined?(:OUTPATIENT_CARE)).to be true
  end

  it "has constant EMERGENCY_CARE" do
    expect(Healthcare.const_defined?(:EMERGENCY_CARE)).to be true
  end

  it "has constant SURGICAL_CARE" do
    expect(Healthcare.const_defined?(:SURGICAL_CARE)).to be true
  end 

  it "has constant HOSPITALIZATION" do
    expect(Healthcare.const_defined?(:HOSPITALIZATION)).to be true
  end

  it "has constant HOME_CARE" do
    expect(Healthcare.const_defined?(:HOME_CARE)).to be true
  end

  it "has constant RESIDENTIAL_CARE" do
    expect(Healthcare.const_defined?(:RESIDENTIAL_CARE)).to be true
  end

  #
  # SurgicalService class tests
  #

  it "exists SurgicalService class" do
    expect(Healthcare::SurgicalService).to be_a(Class)
  end

  surgical_service_1 = Healthcare::SurgicalService.new(1, "Surgical service 1", [], [])

  it "instance SurgicalService class" do
    expect(surgical_service_1).to be_instance_of(Healthcare::SurgicalService)
  end

  it "SurgicalService has getter of id" do
    expect(surgical_service_1).to respond_to(:id)
    expect(surgical_service_1.id).to eq(1)
  end

  it "SurgicalService has getter of name" do
    expect(surgical_service_1).to respond_to(:name)
    expect(surgical_service_1.name).to eq("Surgical service 1")
  end

  it "SurgicalService has getter of operating rooms" do
    expect(surgical_service_1).to respond_to(:operating_rooms)
    expect(surgical_service_1.operating_rooms).to eq([])
  end

  it "SurgicalService has getter of staff" do
    expect(surgical_service_1).to respond_to(:staff)
    expect(surgical_service_1.staff).to eq([])
  end

  it "SurgicalService has method to_s" do
    expect(surgical_service_1).to respond_to(:to_s)
    expect(surgical_service_1.to_s).to be_a(String)
  end

  #
  # OperatingRoom class tests
  #

  it "exists OperatingRoom class" do
    expect(Healthcare::OperatingRoom).to be_a(Class)
  end

  operating_room_1 = Healthcare::OperatingRoom.new(1, "Status 1", [])

  it "instance OperatingRoom class" do
    expect(operating_room_1).to be_instance_of(Healthcare::OperatingRoom)
  end

  it "OperatingRoom has getter of id" do
    expect(operating_room_1).to respond_to(:id)
    expect(operating_room_1.id).to eq(1)
  end

  it "OperatingRoom has getter of status" do
    expect(operating_room_1).to respond_to(:status)
    expect(operating_room_1.status).to eq("Status 1")
  end

  it "OperatingRoom has getter of equipment" do
    expect(operating_room_1).to respond_to(:equipment)
    expect(operating_room_1.equipment).to eq([])
  end

  it "OperatingRoom has method to_s" do
    expect(operating_room_1).to respond_to(:to_s)
    expect(operating_room_1.to_s).to be_a(String)
  end

  #
  # Functional class tests
  #

  it "exists Functional class" do
    expect(Healthcare::Functional).to be_a(Class)
  end

  functional_1 = Healthcare::Functional.new(1, "Status 1", [], 1, 1)

  it "instance Functional class" do
    expect(functional_1).to be_instance_of(Healthcare::Functional)
  end

  it "Functional has getter of invasiveness" do
    expect(functional_1).to respond_to(:invasiveness)
    expect(functional_1.invasiveness).to eq(1)
  end

  it "Functional has getter of anesthesia" do
    expect(functional_1).to respond_to(:anesthesia)
    expect(functional_1.anesthesia).to eq(1)
  end

  it "Functional has method to_s" do
    expect(functional_1).to respond_to(:to_s)
    expect(functional_1.to_s).to be_a(String)
  end

  # Pruebas of inheritance

  it "Functional inherits from OperatingRoom" do
    expect(Healthcare::Functional.superclass).to eq(Healthcare::OperatingRoom)
  end

  it "instance OperatingRoom class" do
    expect(functional_1).to be_kind_of(Healthcare::OperatingRoom)
  end

  it "Functional has getter of id" do
    expect(functional_1).to respond_to(:id)
    expect(functional_1.id).to eq(1)
  end

  it "Functional has getter of status" do
    expect(functional_1).to respond_to(:status)
    expect(functional_1.status).to eq("Status 1")
  end

  it "Functional has getter of equipment" do
    expect(functional_1).to respond_to(:equipment)
    expect(functional_1.equipment).to eq([])
  end

  # 
  # Biosafety class tests
  #

  it "exists Biosafety class" do
    expect(Healthcare::Biosafety).to be_a(Class)
  end

  biosafety_1 = Healthcare::Biosafety.new(1, "Status 1", [], 1, 1)

  it "instance Biosafety class" do
    expect(biosafety_1).to be_instance_of(Healthcare::Biosafety)
  end

  it "Biosafety has getter of cleanliness" do
    expect(biosafety_1).to respond_to(:cleanliness)
    expect(biosafety_1.cleanliness).to eq(1)
  end

  it "Biosafety has getter of sterility" do
    expect(biosafety_1).to respond_to(:sterility)
    expect(biosafety_1.sterility).to eq(1)
  end

  it "Biosafety has method to_s" do
    expect(biosafety_1).to respond_to(:to_s)
    expect(biosafety_1.to_s).to be_a(String)
  end

  # Pruebas of inheritance

  it "Biosafety inherits from OperatingRoom" do
    expect(Healthcare::Biosafety.superclass).to eq(Healthcare::OperatingRoom)
  end

  it "instance OperatingRoom class" do
    expect(biosafety_1).to be_kind_of(Healthcare::OperatingRoom)
  end

  it "Biosafety has getter of id" do
    expect(biosafety_1).to respond_to(:id)
    expect(biosafety_1.id).to eq(1)
  end

  it "Biosafety has getter of status" do
    expect(biosafety_1).to respond_to(:status)
    expect(biosafety_1.status).to eq("Status 1")
  end

  it "Biosafety has getter of equipment" do
    expect(biosafety_1).to respond_to(:equipment)
    expect(biosafety_1.equipment).to eq([])
  end

  #
  # Staff class tests
  #

  it "exists Staff class" do
    expect(Healthcare::Staff).to be_a(Class)
  end

  staff_1 = Healthcare::Staff.new(1, "Staff 1", "Shift 1")

  it "instance Staff class" do
    expect(staff_1).to be_instance_of(Healthcare::Staff)
  end

  it "Staff has getter of id" do
    expect(staff_1).to respond_to(:id)
    expect(staff_1.id).to eq(1)
  end

  it "Staff has getter of name" do
    expect(staff_1).to respond_to(:name)
    expect(staff_1.name).to eq("Staff 1")
  end

  it "Staff has getter of shift" do
    expect(staff_1).to respond_to(:shift)
    expect(staff_1.shift).to eq("Shift 1")
  end

  it "Staff has method to_s" do
    expect(staff_1).to respond_to(:to_s)
    expect(staff_1.to_s).to be_a(String)
  end

  #
  # Anesthesiologist class tests
  #

  it "exists Anesthesiologist class" do
    expect(Healthcare::Anesthesiologist).to be_a(Class)
  end

  anesthesiologist_1 = Healthcare::Anesthesiologist.new(1, "Staff 1", "Shift 1", "Anesthesia 1")

  it "instance Anesthesiologist class" do
    expect(anesthesiologist_1).to be_instance_of(Healthcare::Anesthesiologist)
  end

  it "Anesthesiologist has getter of anesthesia" do
    expect(anesthesiologist_1).to respond_to(:anesthesia)
    expect(anesthesiologist_1.anesthesia).to eq("Anesthesia 1")
  end

  it "Anesthesiologist has method to_s" do
    expect(anesthesiologist_1).to respond_to(:to_s)
    expect(anesthesiologist_1.to_s).to be_a(String)
  end

  # Pruebas of inheritance

  it "Anesthesiologist inherits from Staff" do
    expect(Healthcare::Anesthesiologist.superclass).to eq(Healthcare::Staff)
  end

  it "instance Anesthesiologist class" do
    expect(anesthesiologist_1).to be_kind_of(Healthcare::Staff)
  end

  it "Anesthesiologist has getter of id" do
    expect(anesthesiologist_1).to respond_to(:id)
    expect(anesthesiologist_1.id).to eq(1)
  end

  it "Anesthesiologist has getter of name" do
    expect(anesthesiologist_1).to respond_to(:name)
    expect(anesthesiologist_1.name).to eq("Staff 1")
  end

  it "Anesthesiologist has getter of shift" do
    expect(anesthesiologist_1).to respond_to(:shift)
    expect(anesthesiologist_1.shift).to eq("Shift 1")
  end

  #
  # Assistant class tests
  #

  it "exists Assistant class" do
    expect(Healthcare::Assistant).to be_a(Class)
  end

  assistant_1 = Healthcare::Assistant.new(1, "Staff 1", "Shift 1", "first surgical assistant")

  it "instance Assistant class" do
    expect(assistant_1).to be_instance_of(Healthcare::Assistant)
  end

  it "Assistant not raises ArgumentError with valid specialty" do
    expect { Healthcare::Assistant.new(1, "Staff 1", "Shift 1", "first surgical assistant") }.not_to raise_error
    expect { Healthcare::Assistant.new(1, "Staff 1", "Shift 1", "surgical technologist") }.not_to raise_error
    expect { Healthcare::Assistant.new(1, "Staff 1", "Shift 1", "nurse anesthetist") }.not_to raise_error
  end

  it "Assistant raises ArgumentError with invalid specialty" do
    expect { Healthcare::Assistant.new(1, "Staff 1", "Shift 1", "Specialty 1") }.to raise_error(ArgumentError)
  end

  it "Assistant has getter of specialty" do
    expect(assistant_1).to respond_to(:specialty)
    expect(assistant_1.specialty).to eq("first surgical assistant")
  end

  it "Assistant has method to_s" do
    expect(assistant_1).to respond_to(:to_s)
    expect(assistant_1.to_s).to be_a(String)
  end

  # Pruebas of inheritance

  it "Assistant inherits from Staff" do
    expect(Healthcare::Assistant.superclass).to eq(Healthcare::Staff)
  end

  it "instance Assistant class" do
    expect(assistant_1).to be_kind_of(Healthcare::Staff)
  end

  it "Assistant has getter of id" do
    expect(assistant_1).to respond_to(:id)
    expect(assistant_1.id).to eq(1)
  end

  it "Assistant has getter of name" do
    expect(assistant_1).to respond_to(:name)
    expect(assistant_1.name).to eq("Staff 1")
  end

  it "Assistant has getter of shift" do
    expect(assistant_1).to respond_to(:shift)
    expect(assistant_1.shift).to eq("Shift 1")
  end

  #
  # Surgeon class tests
  #

  it "exists Surgeon class" do
    expect(Healthcare::Surgeon).to be_a(Class)
  end

  surgeon_1 = Healthcare::Surgeon.new(1, "Staff 1", "Shift 1")

  it "instance Surgeon class" do
    expect(surgeon_1).to be_instance_of(Healthcare::Surgeon)
  end

  it "Surgeon has method to_s" do
    expect(surgeon_1).to respond_to(:to_s)
    expect(surgeon_1.to_s).to be_a(String)
  end

  # Pruebas of inheritance

  it "Surgeon inherits from Staff" do
    expect(Healthcare::Surgeon.superclass).to eq(Healthcare::Staff)
  end

  it "instance Surgeon class" do
    expect(surgeon_1).to be_kind_of(Healthcare::Staff)
  end

  it "Surgeon has getter of id" do
    expect(surgeon_1).to respond_to(:id)
    expect(surgeon_1.id).to eq(1)
  end

  it "Surgeon has getter of name" do
    expect(surgeon_1).to respond_to(:name)
    expect(surgeon_1.name).to eq("Staff 1")
  end

  it "Surgeon has getter of shift" do
    expect(surgeon_1).to respond_to(:shift)
    expect(surgeon_1.shift).to eq("Shift 1")
  end

  #
  # Other class tests
  #

  it "exists Other class" do
    expect(Healthcare::Other).to be_a(Class)
  end

  other_1 = Healthcare::Other.new(1, "Staff 1", "Shift 1", "circulating nurse")

  it "instance Other class" do
    expect(other_1).to be_instance_of(Healthcare::Other)
  end

  it "Other not raises ArgumentError with valid specialty" do
    expect { Healthcare::Other.new(1, "Staff 1", "Shift 1", "circulating nurse") }.not_to raise_error
    expect { Healthcare::Other.new(1, "Staff 1", "Shift 1", "resident") }.not_to raise_error
    expect { Healthcare::Other.new(1, "Staff 1", "Shift 1", "student") }.not_to raise_error
  end

  it "Other raises ArgumentError with invalid specialty" do
    expect { Healthcare::Other.new(1, "Staff 1", "Shift 1", "Specialty 1") }.to raise_error(ArgumentError)
  end

  it "Other has getter of specialty" do
    expect(other_1).to respond_to(:specialty)
    expect(other_1.specialty).to eq("circulating nurse")
  end

  it "Other has method to_s" do
    expect(other_1).to respond_to(:to_s)
    expect(other_1.to_s).to be_a(String)
  end

  # Pruebas of inheritance

  it "Other inherits from Staff" do
    expect(Healthcare::Other.superclass).to eq(Healthcare::Staff)
  end

  it "instance Other class" do
    expect(other_1).to be_kind_of(Healthcare::Staff)
  end

  it "Other has getter of id" do
    expect(other_1).to respond_to(:id)
    expect(other_1.id).to eq(1)
  end

  it "Other has getter of name" do
    expect(other_1).to respond_to(:name)
    expect(other_1.name).to eq("Staff 1")
  end

  it "Other has getter of shift" do
    expect(other_1).to respond_to(:shift)
    expect(other_1.shift).to eq("Shift 1")
  end

  #
  # Tests of the operating room count method
  #

  it "OperatingRoom has class method operating_room_count" do
    expect(Healthcare::OperatingRoom).to respond_to(:operating_room_count)
  end

  it "operating_room_count returns integer" do
    expect(Healthcare::OperatingRoom.operating_room_count).to be_a(Integer)
  end

  it "operating_room_count increases when creating instances" do
    expect(Healthcare::OperatingRoom.operating_room_count).to eq(6) 
    # operating_room_1, functional_1, biosafety_1
    # +3 for the equalities
  end

  #
  # Tests of the staff count method
  #

  it "Staff has class method staff_count" do
    expect(Healthcare::Staff).to respond_to(:staff_count)
  end

  it "staff_count returns integer" do
    expect(Healthcare::Staff.staff_count).to be_a(Integer)
  end

  it "staff_count increases when creating instances" do
    expect(Healthcare::Staff.staff_count).to eq(16) 
    # staff_1, anesthesiologist_1, assistant_1 +3 for raise, surgeon_1, other_1 +3 for raise
    # +5 for the equalities
  end

  # 
  # More inheritance tests
  #

  it "All inherit from Object and BasicObject" do
    expect(surgical_service_1).to be_kind_of(Object)
    expect(surgical_service_1).to be_kind_of(BasicObject)
    expect(operating_room_1).to be_kind_of(Object)
    expect(operating_room_1).to be_kind_of(BasicObject)
    expect(functional_1).to be_kind_of(Object)
    expect(functional_1).to be_kind_of(BasicObject)
    expect(biosafety_1).to be_kind_of(Object)
    expect(biosafety_1).to be_kind_of(BasicObject)
    expect(staff_1).to be_kind_of(Object)
    expect(staff_1).to be_kind_of(BasicObject)
    expect(anesthesiologist_1).to be_kind_of(Object)
    expect(anesthesiologist_1).to be_kind_of(BasicObject)
    expect(assistant_1).to be_kind_of(Object)
    expect(assistant_1).to be_kind_of(BasicObject)
    expect(surgeon_1).to be_kind_of(Object)
    expect(surgeon_1).to be_kind_of(BasicObject)
    expect(other_1).to be_kind_of(Object)
    expect(other_1).to be_kind_of(BasicObject)
  end

  #
  # Public visibility tests
  #

  it "public instance method can be called from outside" do
    expect(surgical_service_1.to_s).to eq("")
    expect(operating_room_1.to_s).to eq("")
    expect(functional_1.to_s).to eq("")
    expect(biosafety_1.to_s).to eq("")
    expect(staff_1.to_s).to eq("")
    expect(anesthesiologist_1.to_s).to eq("")
    expect(assistant_1.to_s).to eq("")
    expect(surgeon_1.to_s).to eq("")
    expect(other_1.to_s).to eq("")
  end

  it "public instance method responds to" do
    expect(surgical_service_1).to respond_to(:to_s)
    expect(operating_room_1).to respond_to(:to_s)
    expect(functional_1).to respond_to(:to_s)
    expect(biosafety_1).to respond_to(:to_s)
    expect(staff_1).to respond_to(:to_s)
    expect(anesthesiologist_1).to respond_to(:to_s)
    expect(assistant_1).to respond_to(:to_s)
    expect(surgeon_1).to respond_to(:to_s)
    expect(other_1).to respond_to(:to_s)
  end

  it "public class method can be called from outside" do
    expect { Healthcare::OperatingRoom.operating_room_count }.not_to raise_error
    expect { Healthcare::Staff.staff_count }.not_to raise_error
  end

  it "public class method responds to" do
    expect(Healthcare::OperatingRoom).to respond_to(:operating_room_count)
    expect(Healthcare::Staff).to respond_to(:staff_count)
  end

  it "attr_reader allows reading" do
    expect(surgical_service_1.id).to eq(1)
    expect(operating_room_1.id).to eq(1)
    expect(functional_1.id).to eq(1)
    expect(biosafety_1.id).to eq(1)
    expect(staff_1.id).to eq(1)
    expect(anesthesiologist_1.id).to eq(1)
    expect(assistant_1.id).to eq(1)
    expect(surgeon_1.id).to eq(1)
    expect(other_1.id).to eq(1)
  end
  
  it "constants are accessible" do
    expect(Healthcare::OUTPATIENT_CARE).to eq(1)
    expect(Healthcare::EMERGENCY_CARE).to eq(2)
    expect(Healthcare::SURGICAL_CARE).to eq(3)
    expect(Healthcare::HOSPITALIZATION).to eq(4)
    expect(Healthcare::HOME_CARE).to eq(5)
    expect(Healthcare::RESIDENTIAL_CARE).to eq(6)
  end

  #
  # Private visibility tests
  #

  it "private instance method cannot be called from outside" do
    expect { surgical_service_1.initialize }.to raise_error(NoMethodError)
    expect { operating_room_1.initialize }.to raise_error(NoMethodError)
    expect { functional_1.initialize }.to raise_error(NoMethodError)
    expect { biosafety_1.initialize }.to raise_error(NoMethodError)
    expect { staff_1.initialize }.to raise_error(NoMethodError)
    expect { anesthesiologist_1.initialize }.to raise_error(NoMethodError)
    expect { assistant_1.initialize }.to raise_error(NoMethodError)
    expect { surgeon_1.initialize }.to raise_error(NoMethodError)
    expect { other_1.initialize }.to raise_error(NoMethodError)
  end  


  it "private instance method does not respond to" do
    expect(surgical_service_1).not_to respond_to(:initialize)
    expect(operating_room_1).not_to respond_to(:initialize)
    expect(functional_1).not_to respond_to(:initialize)
    expect(biosafety_1).not_to respond_to(:initialize)
    expect(staff_1).not_to respond_to(:initialize)
    expect(anesthesiologist_1).not_to respond_to(:initialize)
    expect(assistant_1).not_to respond_to(:initialize)
    expect(surgeon_1).not_to respond_to(:initialize)
    expect(other_1).not_to respond_to(:initialize)
  end

  it "private class method cannot be called on instances" do
    expect { operating_room_1.operating_room_count }.to raise_error(NoMethodError)
    expect { staff_1.staff_count }.to raise_error(NoMethodError)
  end

  it "private class method does not respond to" do
    expect(operating_room_1).not_to respond_to(:operating_room_count)
    expect(staff_1).not_to respond_to(:staff_count)
  end

  it "attr_reader does not allow writing" do
    expect { surgical_service_1.id = 2 }.to raise_error(NoMethodError)
    expect { operating_room_1.id = 2 }.to raise_error(NoMethodError)
    expect { functional_1.id = 2 }.to raise_error(NoMethodError)
    expect { biosafety_1.id = 2 }.to raise_error(NoMethodError)
    expect { staff_1.id = 2 }.to raise_error(NoMethodError)
    expect { anesthesiologist_1.id = 2 }.to raise_error(NoMethodError)
    expect { assistant_1.id = 2 }.to raise_error(NoMethodError)
    expect { surgeon_1.id = 2 }.to raise_error(NoMethodError)
    expect { other_1.id = 2 }.to raise_error(NoMethodError) 
  end

  it "instance variables are not accessible directly" do
    # expect { surgical_service_1.@id }.to raise_error(SyntaxError)
    # expect { operating_room_1.@id }.to raise_error(SyntaxError)
    # expect { functional_1.@id }.to raise_error(SyntaxError)
    # expect { biosafety_1.@id }.to raise_error(SyntaxError)
    # expect { staff_1.@id }.to raise_error(SyntaxError)
    # expect { anesthesiologist_1.@id }.to raise_error(SyntaxError)
    # expect { assistant_1.@id }.to raise_error(SyntaxError)
    # expect { surgeon_1.@id }.to raise_error(SyntaxError)
    # expect { other_1.@id }.to raise_error(SyntaxError)
  end

  it "class variables are not accessible directly" do
    # expect { Healthcare::OperatingRoom.@@operating_room_count }.to raise_error(SyntaxError)
    # expect { Healthcare::Staff.@@staff_count }.to raise_error(SyntaxError)
  end

  #
  # Equality tests
  #

  surgical_service_2 = Healthcare::SurgicalService.new(2, "Surgical service 2", [], [])
  operating_room_2 = Healthcare::OperatingRoom.new(2, "Status 2", [])
  functional_2 = Healthcare::Functional.new(2, "Status 2", [], 2, 2)
  biosafety_2 = Healthcare::Biosafety.new(2, "Status 2", [], 2, 2)
  staff_2 = Healthcare::Staff.new(2, "Staff 2", "Shift 2")
  anesthesiologist_2 = Healthcare::Anesthesiologist.new(2, "Staff 2", "Shift 2", "Anesthesia 2")
  assistant_2 = Healthcare::Assistant.new(2, "Staff 2", "Shift 2", "surgical technologist")
  surgeon_2 = Healthcare::Surgeon.new(2, "Staff 2", "Shift 2")
  other_2 = Healthcare::Other.new(2, "Staff 2", "Shift 2", "resident")

  it "returns true for objects with same values" do
    expect(surgical_service_1 == surgical_service_1).to be true
    expect(operating_room_1 == operating_room_1).to be true
    expect(functional_1 == functional_1).to be true
    expect(biosafety_1 == biosafety_1).to be true
    expect(staff_1 == staff_1).to be true
    expect(anesthesiologist_1 == anesthesiologist_1).to be true
    expect(assistant_1 == assistant_1).to be true
    expect(surgeon_1 == surgeon_1).to be true
    expect(other_1 == other_1).to be true
  end

  it "returns false for objects with different values" do
    expect(surgical_service_1 == surgical_service_2).to be false
    expect(operating_room_1 == operating_room_2).to be false
    expect(functional_1 == functional_2).to be false
    expect(biosafety_1 == biosafety_2).to be false
    expect(staff_1 == staff_2).to be false
    expect(anesthesiologist_1 == anesthesiologist_2).to be false
    expect(assistant_1 == assistant_2).to be false
    expect(surgeon_1 == surgeon_2).to be false
    expect(other_1 == other_2).to be false 
  end

  it "returns false for different classes" do
    expect(surgical_service_1 == "").to be false
    expect(operating_room_1 == "").to be false
    expect(functional_1 == "").to be false
    expect(biosafety_1 == "").to be false
    expect(staff_1 == "").to be false
    expect(anesthesiologist_1 == "").to be false
    expect(assistant_1 == "").to be false
    expect(surgeon_1 == "").to be false
    expect(other_1 == "").to be false
  end

  it "returns true for objects with same values and type" do
    expect(surgical_service_1.eql?(surgical_service_1)).to be true
    expect(operating_room_1.eql?(operating_room_1)).to be true
    expect(functional_1.eql?(functional_1)).to be true
    expect(biosafety_1.eql?(biosafety_1)).to be true
    expect(staff_1.eql?(staff_1)).to be true
    expect(anesthesiologist_1.eql?(anesthesiologist_1)).to be true
    expect(assistant_1.eql?(assistant_1)).to be true
    expect(surgeon_1.eql?(surgeon_1)).to be true
    expect(other_1.eql?(other_1)).to be true
  end

  it "returns false for objects with different values" do
    expect(surgical_service_1.eql?(surgical_service_2)).to be false
    expect(operating_room_1.eql?(operating_room_2)).to be false
    expect(functional_1.eql?(functional_2)).to be false
    expect(biosafety_1.eql?(biosafety_2)).to be false
    expect(staff_1.eql?(staff_2)).to be false
    expect(anesthesiologist_1.eql?(anesthesiologist_2)).to be false
    expect(assistant_1.eql?(assistant_2)).to be false
    expect(surgeon_1.eql?(surgeon_2)).to be false
    expect(other_1.eql?(other_2)).to be false
  end

  it "returns true only for same object" do
    expect(surgical_service_1.equal?(surgical_service_1)).to be true
    expect(operating_room_1.equal?(operating_room_1)).to be true
    expect(functional_1.equal?(functional_1)).to be true
    expect(biosafety_1.equal?(biosafety_1)).to be true
    expect(staff_1.equal?(staff_1)).to be true
    expect(anesthesiologist_1.equal?(anesthesiologist_1)).to be true
    expect(assistant_1.equal?(assistant_1)).to be true
    expect(surgeon_1.equal?(surgeon_1)).to be true
    expect(other_1.equal?(other_1)).to be true
  end

  it "returns false for different objects" do
    expect(surgical_service_1.equal?(surgical_service_2)).to be false
    expect(operating_room_1.equal?(operating_room_2)).to be false
    expect(functional_1.equal?(functional_2)).to be false
    expect(biosafety_1.equal?(biosafety_2)).to be false
    expect(staff_1.equal?(staff_2)).to be false
    expect(anesthesiologist_1.equal?(anesthesiologist_2)).to be false
    expect(assistant_1.equal?(assistant_2)).to be false
    expect(surgeon_1.equal?(surgeon_2)).to be false
    expect(other_1.equal?(other_2)).to be false
  end

end