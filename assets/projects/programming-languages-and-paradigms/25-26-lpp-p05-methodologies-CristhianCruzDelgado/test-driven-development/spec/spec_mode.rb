require_relative '../lib/mode.rb'

RSpec.describe 'mode' do
  describe 'mode' do
    it 'computes the mode of an array of numbers' do
      expect(mode([1, 2, 2, 3])).to eq(2)
    end

    it 'returns several modes when there is a tie' do
      expect(mode([1, 2, 2, 3, 3])).to match_array([2, 3])
    end

    it 'ignores nil and non-numeric values and returns nil when no numbers remain' do
      expect(mode([nil, 'a'])).to be_nil
    end    
  end
end