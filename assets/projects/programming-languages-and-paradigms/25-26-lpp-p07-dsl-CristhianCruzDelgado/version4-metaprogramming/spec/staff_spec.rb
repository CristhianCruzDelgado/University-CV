# frozen_string_literal: true

RSpec.describe Healthcare do
  describe "Staff" do

    # Staff class tests

    it "class Staff has the correct type" do
      expect(Healthcare::Staff).to be_a(Class)
    end

    it "class Staff is a subclass of Object" do
      expect(Healthcare::Staff.superclass).to eq(Object)
    end

    it "class Staff includes Comparable" do
      expect(Healthcare::Staff).to include(Comparable)
    end

    # Staff instance tests
    
    it "Staff instance responds correctly" do
      expect(Healthcare::Staff).to respond_to(:new)
    end

    it "Staff instance works correctly" do
      expect { Healthcare::Staff.new(1, "", "") }.not_to raise_error
    end

    staff = Healthcare::Staff.new(1, "name", "shift")

    it "Staff instance is an instance of Staff" do
      expect(staff).to be_instance_of(Healthcare::Staff)
    end

    # inheritance tests

    it "Staff instance has the correct type" do
      expect(staff).to be_a(Healthcare::Staff)
    end

    it "Staff instance is a Comparable" do
      expect(staff).to be_a(Comparable)
    end

    it "Staff instance is an Object and a BasicObject" do
      expect(staff).to be_a(Object)
      expect(staff).to be_a(BasicObject)
    end

    # Staff specific method tests

    it "initialize method of Staff does not respond" do
      expect(staff).not_to respond_to(:initialize)
    end

    it "initialize method of Staff is private" do
      expect { staff.initialize }.to raise_error(NoMethodError)
    end

    it "getter method id of Staff responds correctly" do
      expect(staff).to respond_to(:id)
    end

    it "getter method id of Staff has the correct type" do
      expect(staff.id).to be_a(Integer)
    end

    it "getter method id of Staff correct values" do
      expect(staff.id).to eq(1)
    end

    it "setter method id of Staff does not exist" do
      expect { staff.id = 2 }.to raise_error(NoMethodError)
    end

    it "getter method name of Staff responds correctly" do
      expect(staff).to respond_to(:name)
    end

    it "getter method name of Staff has the correct type" do
      expect(staff.name).to be_a(String)
    end

    it "getter method name of Staff correct values" do
      expect(staff.name).to eq("name")
    end

    it "setter method name of Staff does not exist" do
      expect { staff.name = "" }.to raise_error(NoMethodError)
    end

    it "getter method shift of Staff responds correctly" do
      expect(staff).to respond_to(:shift)
    end

    it "getter method shift of Staff has the correct type" do
      expect(staff.shift).to be_a(String)
    end

    it "getter method turnos of Staff correct values" do
      expect(staff.shift).to eq("shift")
    end

    it "setter method shift of Staff does not exist" do
      expect { staff.shift = "" }.to raise_error(NoMethodError)
    end

    it "method to_s of Staff responds correctly" do
      expect(staff).to respond_to(:to_s)
    end

    it "method to_s of Staff has the correct type" do
      expect(staff.to_s).to be_a(String)
    end

    it "method to_s of Staff correct values" do
      expect(staff.to_s).to eq("name")
    end

    # Equality tests

    staff_ = Healthcare::Staff.new(2, "", "")

    it "equality of values" do
      expect(staff == staff).to eq(true)
      expect(staff_ == staff_).to eq(true)
    end

    it "equality of values and class" do
      expect(staff.eql?(staff)).to eq(true)
      expect(staff_.eql?(staff_)).to eq(true)
    end

    it "equality of objects" do
      expect(staff.equal?(staff)).to eq(true)
      expect(staff_.equal?(staff_)).to eq(true)
    end

    it "inequality of values" do
      expect(staff == staff_).to eq(false)
      expect(staff_ == staff).to eq(false)
    end

    it "inequality with another class" do
      expect(staff == "").to eq(false)
      expect(staff_ == "").to eq(false)
    end

    it "inequality of values or class" do
      expect(staff.eql?(staff_)).to eq(false)
      expect(staff_.eql?(staff)).to eq(false)
    end

    it "inequality of objects" do
      expect(staff.equal?(staff_)).to eq(false)
      expect(staff_.equal?(staff)).to eq(false)
    end

    # Pruebas Comparable

    it "method <=> of Staff responds correctly" do
      expect(staff).to respond_to(:<=>)
    end

    it "Staff <=>: smaller values and smaller or equal values" do
      expect(staff < staff_).to eq(true)
      expect(staff <= staff_).to eq(true)

      expect(staff <= staff).to eq(true)
      expect(staff_ <= staff_).to eq(true)
    end

    it "Staff <=>: greater values and greater or equal values" do
      expect(staff_ > staff).to eq(true)
      expect(staff_ >= staff).to eq(true)

      expect(staff >= staff).to eq(true)
      expect(staff_ >= staff_).to eq(true)
    end

    it "Staff <=>: values in between" do
      staff__ = Healthcare::Staff.new(3, "", "")
      expect(staff_.between?(staff, staff__)).to eq(true)
    end

    it "Staff <=>" do
      expect(staff <=> staff_).to eq(-1)

      expect(staff <=> staff).to eq(0)
      expect(staff <=> staff).to eq(0)

      expect(staff_ <=> staff).to eq(1)

      expect(staff <=> "").to eq(nil)
    end

    ###########################################################################

    it "method staff_count of Staff responds correctly" do
      expect(Healthcare::Staff).to respond_to(:staff_count)
    end

    it "method staff_count of Staff has the correct type" do
      expect(Healthcare::Staff.staff_count).to be_a(Integer)
    end

    it "method staff_count of Staff correct values" do
      expect(Healthcare::Staff.staff_count).to eq(35)
    end

  end
end