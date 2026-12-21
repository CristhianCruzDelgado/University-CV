require_relative '../lib/median.rb'

RSpec.describe 'median' do
  describe 'median' do
    it 'computes the median of an array with an odd length' do
      expect(median([3, 1, 2])).to eq(2)
    end

    it 'computes the median of an array with an even length (average of the two middle values)' do
      expect(median([1, 2, 3, 4])).to eq(2.5)
    end
    
    it 'ignores nil and non-numeric values when computing the median' do
      expect(median([1, nil, 'a', 3])).to eq(2.0)
    end       
  end
end