require_relative '../lib/mean.rb'

RSpec.describe 'mean' do
  describe 'mean' do
    it 'computes the arithmetic mean of an array of numbers' do
      expect(mean([1, 2, 3, 4])).to eq(2.5)
    end

    it 'ignores nil values inside the array when computing the mean' do
      expect(mean([1, nil, 3])).to eq(2.0)
    end

    it 'ignores non-numeric values (strings, booleans) when computing the mean' do
      expect(mean([1, 'a', 3, true, 2.0])).to eq(2.0)
    end
  end
end
