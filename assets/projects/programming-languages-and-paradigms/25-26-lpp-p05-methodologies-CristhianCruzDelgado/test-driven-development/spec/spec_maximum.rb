require_relative '../lib/maximum.rb'

RSpec.describe 'maximum' do
  describe 'maximum' do
    it 'returns the maximum of a simple array' do
      expect(maximum([1, 2])).to eq(2)
    end

    it 'ignores nil values and returns the maximum of the numeric ones' do
      expect(maximum([1, nil, 3])).to eq(3)
    end
    
    it 'accepts a Range (Enumerable) and returns its maximum' do
      expect(maximum(1..3)).to eq(3)
    end    
  end
end