# frozen_string_literal: true

RSpec.describe Healthcare do
  describe "Assistant" do

    # Assistant class tests

    it "class Assistant has the correct type" do
      expect(Healthcare::Assistant).to be_a(Class)
    end

    it "class Assistant is a subclass of staff" do
      expect(Healthcare::Assistant.superclass).to eq(Healthcare::Staff)
    end

    # Assistant instance tests
    
    it "Assistant instance responds correctly" do
      expect(Healthcare::Assistant).to respond_to(:new)
    end

    it "Assistant instance works correctly" do
      expect { Healthcare::Assistant.new(1, "", "", "first surgical assistant") }.not_to raise_error
      expect { Healthcare::Assistant.new(1, "", "", "surgical technologist") }.not_to raise_error
      expect { Healthcare::Assistant.new(1, "", "", "nurse anesthetist") }.not_to raise_error
    end

    it "Assistant instance with an invalid specialty" do
      expect { Healthcare::Assistant.new(1, "", "", "") }.to raise_error(ArgumentError)
    end

    assistant = Healthcare::Assistant.new(1, "name", "shift", "first surgical assistant")

    it "Assistant instance is an instance of Assistant" do
      expect(assistant).to be_instance_of(Healthcare::Assistant)
    end

    # inheritance tests

    it "Assistant instance has the correct type" do
      expect(assistant).to be_a(Healthcare::Assistant)
    end

    it "Assistant instance is a Staff" do
      expect(assistant).to be_a(Healthcare::Staff)
    end

    it "Assistant instance is a Comparable" do
      expect(assistant).to be_a(Comparable)
    end

    it "Assistant instance is an Object and a BasicObject" do
      expect(assistant).to be_a(Object)
      expect(assistant).to be_a(BasicObject)
    end

    # Assistant specific method tests

    it "initialize method of Assistant does not respond" do
      expect(assistant).not_to respond_to(:initialize)
    end

    it "initialize method of Assistant is private" do
      expect { assistant.initialize }.to raise_error(NoMethodError)
    end

    it "getter method specialty of Assistant responds correctly" do
      expect(assistant).to respond_to(:specialty)
    end

    it "getter method specialty of Assistant correct values" do
      expect(assistant.specialty).to eq("first surgical assistant")
    end

    it "setter method specialty of Assistant does not exist" do
      expect { assistant.specialty = "surgical technologist" }.to raise_error(NoMethodError)
    end

    it "method to_s of Assistant responds correctly" do
      expect(assistant).to respond_to(:to_s)
    end

    it "method to_s of Assistant has the correct type" do
      expect(assistant.to_s).to be_a(String)
    end

    it "method to_s of Assistant correct values" do
      expect(assistant.to_s).to eq("name")
    end

    # polymorphism tests

    it "getter method id of Staff responds correctly" do
      expect(assistant).to respond_to(:id)
    end

    it "getter method name of Staff responds correctly" do
      expect(assistant).to respond_to(:name)
    end

    it "getter method shift of Staff responds correctly" do
      expect(assistant).to respond_to(:shift)
    end

    # Equality tests

    assistant_ = Healthcare::Assistant.new(2, "", "", "first surgical assistant")

    it "equality of values" do
      expect(assistant == assistant).to eq(true)
      expect(assistant_ == assistant_).to eq(true)
    end

    it "equality of values and class" do
      expect(assistant.eql?(assistant)).to eq(true)
      expect(assistant_.eql?(assistant_)).to eq(true)
    end

    it "equality of objects" do
      expect(assistant.equal?(assistant)).to eq(true)
      expect(assistant_.equal?(assistant_)).to eq(true)
    end

    it "inequality of values" do
      expect(assistant == assistant_).to eq(false)
      expect(assistant_ == assistant).to eq(false)
    end

    it "inequality with another class" do
      expect(assistant == "").to eq(false)
      expect(assistant_ == "").to eq(false)
    end

    it "inequality of values or class" do
      expect(assistant.eql?(assistant_)).to eq(false)
      expect(assistant_.eql?(assistant)).to eq(false)
    end

    it "inequality of objects" do
      expect(assistant.equal?(assistant_)).to eq(false)
      expect(assistant_.equal?(assistant)).to eq(false)
    end

    # Pruebas Comparable

    it "method <=> of Staff responds correctly" do
      expect(assistant).to respond_to(:<=>)
    end

    it "Assistant <=>: smaller values and smaller or equal values" do
      expect(assistant < assistant_).to eq(true)
      expect(assistant <= assistant_).to eq(true)

      expect(assistant <= assistant).to eq(true)
      expect(assistant_ <= assistant_).to eq(true)
    end

    it "Assistant <=>: greater values and greater or equal values" do
      expect(assistant_ > assistant).to eq(true)
      expect(assistant_ >= assistant).to eq(true)

      expect(assistant >= assistant).to eq(true)
      expect(assistant_ >= assistant_).to eq(true)
    end

    it "Assistant <=>: values in between" do
      assistant__ = Healthcare::Assistant.new(3, "", "", "first surgical assistant")
      expect(assistant_.between?(assistant, assistant__)).to eq(true)
    end

    it "Assistant <=>" do
      expect(assistant <=> assistant_).to eq(-1)

      expect(assistant <=> assistant).to eq(0)
      expect(assistant <=> assistant).to eq(0)

      expect(assistant_ <=> assistant).to eq(1)

      expect(assistant <=> "").to eq(nil)
    end
  end
end