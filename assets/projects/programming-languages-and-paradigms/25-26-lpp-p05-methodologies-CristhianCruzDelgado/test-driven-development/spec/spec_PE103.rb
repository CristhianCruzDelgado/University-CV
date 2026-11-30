require_relative '../lib/statistics_Pe103.rb'

RSpec.describe 'mean_and_mode' do
  describe 'mean_and_mode' do
    it 'computes the mean and the mode of a simple array' do
      expect(mean_and_mode([1, 2, 3])).to eq([2.0, 1])
    end

    it 'correctly computes the mean and mode of an array with repeated values' do
      expect(mean_and_mode([1, 2, 2, 3, 3, 3])).to eq([2.3333333333333335, 3])
    end

    it 'correctly computes the mean and the mode of [1,2,3,4,3,4,3] using concurrency' do
      array = [1,2,3,4,3,4,3]
      expect(mean_and_mode(array)).to eq([2.857142857142857, 3])
    end
  end
end