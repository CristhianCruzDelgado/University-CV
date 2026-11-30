# frozen_string_literal: true

RSpec.describe Healthcare do
  describe "SurgicalDSL" do

    # SurgicalDSL class tests

    it "class SurgicalDSL has the correct type" do
      expect(Healthcare::SurgicalDSL).to be_a(Class)
    end

    it "class SurgicalDSL is a subclass of Object" do
      expect(Healthcare::SurgicalDSL.superclass).to eq(Object)
    end

    # SurgicalDSL instance tests
    
    it "SurgicalDSL instance responds correctly" do
      expect(Healthcare::SurgicalDSL).to respond_to(:new)
    end

    it "SurgicalDSL instance works correctly" do
      expect { Healthcare::SurgicalDSL.new(1, "name") }.not_to raise_error
      expect { Healthcare::SurgicalDSL.new(1, "name") do 
               end
             }.not_to raise_error
    end

    surgical_dsl = Healthcare::SurgicalDSL.new(1, "name")

    it "SurgicalDSL instance is an instance of SurgicalDSL" do
      expect(surgical_dsl).to be_instance_of(Healthcare::SurgicalDSL)
    end

    # inheritance tests

    it "SurgicalDSL instance has the correct type" do
      expect(surgical_dsl).to be_a(Healthcare::SurgicalDSL)
    end

    it "SurgicalDSL instance is an Object and a BasicObject" do
      expect(surgical_dsl).to be_a(Object)
      expect(surgical_dsl).to be_a(BasicObject)
    end

    # SurgicalDSL specific method tests

    it "initialize method of SurgicalDSL does not respond" do
      expect(surgical_dsl).not_to respond_to(:initialize)
    end

    it "initialize method of SurgicalDSL is private" do
      expect { surgical_dsl.initialize }.to raise_error(NoMethodError)
    end

    it "getter method surgical_service of SurgicalDSL responds correctly" do
      expect(surgical_dsl).to respond_to(:surgical_service)
    end

    it "getter method surgical_service of SurgicalDSL correct values" do
      expect(surgical_dsl.surgical_service).to eq(nil)
    end

    it "setter method surgical_service of SurgicalDSL does not exist" do
      expect { surgical_dsl.surgical_service = Healthcare::SurgicalDSL.new(1, "name") }.to raise_error(NoMethodError)
    end

    it "method to_s of SurgicalDSL responds correctly" do
      expect(surgical_dsl).to respond_to(:to_s)
    end

    it "method to_s of SurgicalDSL has the correct type" do
      expect(surgical_dsl.to_s).to be_a(String)
    end

    it "method to_s of SurgicalDSL correct values" do
      expect(surgical_dsl.to_s).to eq(<<~STRING
        Surgical Service: name 1
        ============================================================

        Type: Minor Surgery
        Price: 1.0 euros

        Equipment:
        - None

        Rooms:
        - None

        Staff:
        - None
      STRING
      .strip + "\n")
    end

    # equality tests

    surgical_dsl_ = Healthcare::SurgicalDSL.new(1, "name")

    it "equality of values" do
      expect(surgical_dsl == surgical_dsl).to eq(true)
      expect(surgical_dsl_ == surgical_dsl_).to eq(true)
    end

    it "equality of values and class" do
      expect(surgical_dsl.eql?(surgical_dsl)).to eq(true)
      expect(surgical_dsl_.eql?(surgical_dsl_)).to eq(true)
    end

    it "equality of objects" do
      expect(surgical_dsl.equal?(surgical_dsl)).to eq(true)
      expect(surgical_dsl_.equal?(surgical_dsl_)).to eq(true)
    end

    it "inequality of values" do
      expect(surgical_dsl == surgical_dsl_).to eq(false)
      expect(surgical_dsl_ == surgical_dsl).to eq(false)
    end

    it "inequality with another class" do
      expect(surgical_dsl == "").to eq(false)
      expect(surgical_dsl_ == "").to eq(false)
    end

    it "inequality of values or class" do
      expect(surgical_dsl.eql?(surgical_dsl_)).to eq(false)
      expect(surgical_dsl_.eql?(surgical_dsl)).to eq(false)
    end

    it "inequality of objects" do
      expect(surgical_dsl.equal?(surgical_dsl_)).to eq(false)
      expect(surgical_dsl_.equal?(surgical_dsl)).to eq(false)
    end 

    # non-basic behaviour tests of the SurgicalDSL methods

    complete_dsl = Healthcare::SurgicalDSL.new(1, "name") do
      type :major # :minor
      price 1.0
      equipment do
        general_anesthesia_system 1 # general_anesthesia_system
        multiparameter_monitors 1 # simple_monitors
        resuscitation_equipment 1
        mechanical_ventilator 1
      end

      operating_room :id => 1, :name => "name", :status => "free", :type => "ISO 5" do # :status => "occupied" / :type => "ISO 6"|"ISO 7"|"Grade A"|"Grade B"|"Grade C"
        staff :id => 1, :name => "name", :shift => "morning", :specialty => "anesthesiologist" 
      end

      staff :id => 2, :name => "name", :shift => "morning", :specialty => "anesthesiologist" # :shift => "afternoon" / :specialty => "assistant"|"surgeon"|"other"
    end

    it "method type of SurgicalDSL responds correctly" do
      expect(complete_dsl).to respond_to(:type)
    end

    it "method type of SurgicalDSL correct values" do
      expect(complete_dsl.instance_variable_get(:@type)).to eq(:major)
    end

    it "method price of SurgicalDSL responds correctly" do
      expect(complete_dsl).to respond_to(:price)
    end

    it "method price of SurgicalDSL correct values" do
      expect(complete_dsl.instance_variable_get(:@price)).to eq(1.0)
    end

    it "method equipment responds correctly" do
      expect(complete_dsl).to respond_to(:equipment)
    end

    it "method equipment responds correctly" do
      expect(complete_dsl).to respond_to(:general_anesthesia_system)
    end

    it "method equipment responds correctly" do
      expect(complete_dsl).to respond_to(:multiparameter_monitors)
    end

    it "method equipment responds correctly" do
      expect(complete_dsl).to respond_to(:resuscitation_equipment)
    end

    it "method equipment responds correctly" do
      expect(complete_dsl).to respond_to(:mechanical_ventilator)
    end

    it "method equipment responds correctly" do
      expect(complete_dsl).to respond_to(:local_anesthesia_system)
    end

    it "method equipment responds correctly" do
      expect(complete_dsl).to respond_to(:simple_monitors)
    end

    it "method equipment of SurgicalDSL correct values" do
      equipment = complete_dsl.instance_variable_get(:@equipment)
      expect(equipment[:general_anesthesia_system]).to eq(1)
      expect(equipment[:multiparameter_monitors]).to eq(1)
      expect(equipment[:resuscitation_equipment]).to eq(1)
      expect(equipment[:mechanical_ventilator]).to eq(1)
      expect(equipment.keys.size).to eq(4)
    end

    it "method operating room responds correctly" do
      expect(complete_dsl).to respond_to(:operating_room)
    end

    it "method operating room of SurgicalDSL correct values" do
      operating_rooms = complete_dsl.instance_variable_get(:@operating_room_list)
      expect(operating_rooms.size).to eq(1)
      expect(operating_rooms.first.id).to eq(1)
    end

    it "method staff responds correctly" do
      expect(complete_dsl).to respond_to(:staff)
    end

    it "method staff of SurgicalDSL has the correct type" do
      staff = complete_dsl.instance_variable_get(:@operating_room_list)
      expect(staff.size).to eq(1)
      expect(staff.first.id).to eq(1)
    end

    it "method create_service of SurgicalDSL responds correctly" do
      expect(complete_dsl).to respond_to(:create_service)
    end

    it "method create_service of SurgicalDSL has the correct type" do
      expect(complete_dsl.create_service).to be_a(Healthcare::MajorSurgery)
    end

    it "method create_serivico of SurgicalDSL correct values" do
      expect(complete_dsl.create_service).to eq(Healthcare::MajorSurgery.new(1, "name", [Healthcare::Biosafety.new(1, "name", "free", [Healthcare::Anesthesiologist.new(1, "name", "morning")], "ISO 5")], [Healthcare::Anesthesiologist.new(2, "name", "morning")], 1.0, 1, 1, 1, 1))
    end

    # equipment tests

    it "equipment runs the block in the instance context" do
      complete_dsl.equipment do
        general_anesthesia_system(1)
      end
      expect(complete_dsl.instance_variable_get(:@equipment)[:general_anesthesia_system]).to eq(1)
    end

    it "general_anesthesia_system assigns the value correctly" do
      complete_dsl.send(:general_anesthesia_system, 1)
      expect(complete_dsl.instance_variable_get(:@equipment)[:general_anesthesia_system]).to eq(1)
    end

    # operating room tests

    it "operating_room creates Biosafety when the type includes ISO" do
      complete_dsl.operating_room({id: 2, name: "name", status: "occupied", type: "ISO 5"})
      expect(complete_dsl.instance_variable_get(:@operating_room_list).first).to be_a(Healthcare::Biosafety)

      @current_operating_room = nil
    end

    # staff tests

    it "staff creates an Anesthesiologist correctly" do
      complete_dsl.staff(id: 1, name: "name", shift: "afternoon", specialty: "anesthesiologist")
      staff = complete_dsl.instance_variable_get(:@staff_list).first
    end

    # functional tests

    it "equipment accepts blocks" do
      expect(surgical_dsl.equipment() {}).to eq(nil)
    end

    it "operating_room accepts blocks" do
      expect(surgical_dsl.operating_room({id: 3, name: "name", status: "occupied", type: "ISO 5"}) {}).to eq(nil)
    end

    it "no side effects on the operating room" do
      hash = {id: 4, name: "name", status: "occupied", type: "ISO 5"}
      hash_dup = hash.dup
      expect(hash).to eq(hash_dup)
      expect(surgical_dsl.operating_room(hash) {}).to eq(nil)
      expect(hash).to eq(hash_dup)
    end

    it "no side effects on the staff" do
      hash = {id: 2, name: "name", shift: "afternoon", specialty: "anesthesiologist"}
      hash_dup = hash.dup
      expect(hash).to eq(hash_dup)
      expect(surgical_dsl.staff(hash)).to eq(surgical_dsl.instance_variable_get(:@staff_list))
      expect(hash).to eq(hash_dup)
    end

    it "always gives the same result" do
      staff = complete_dsl.instance_variable_get(:@staff_list)
      names = staff.map(&:name).join(', ')
      expect(names).to eq("name, name, name")
      expect(staff.map(&:name).join(', ')).to eq(staff.map(&:name).join(', '))
    end

    it "equipment captures context with instance_eval" do
      context = nil
      dsl = Healthcare::SurgicalDSL.new(1, "Test") do
        equipment do
          context = self
          general_anesthesia_system 1
        end
      end
      
      expect(context).to eq(dsl)
    end

    # print surgical_dsl to debug
    
    puts complete_dsl.to_s

    it "method to_s of SurgicalDSL correct values" do
      expect(complete_dsl.to_s).to eq(<<~STRING
        Surgical Service: name 1
        ============================================================

        Type: Major Surgery
        Price: 1.0 euros

        Equipment:
        - general_anesthesia_system: 1
        - multiparameter_monitors: 1
        - resuscitation_equipment: 1
        - mechanical_ventilator: 1

        Rooms:
        - Operating room: name, status: free, type: ISO 5, equipment: (name)
        - Operating room: name, status: occupied, type: ISO 5
        
        Staff:
        - Anesthesiologist: name, shift: morning
        - Anesthesiologist: name, shift: morning
        - Anesthesiologist: name, shift: afternoon
      STRING
      .strip + "\n")
    end
  end
end