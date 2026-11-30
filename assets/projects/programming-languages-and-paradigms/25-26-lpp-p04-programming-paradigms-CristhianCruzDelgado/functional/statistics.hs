import Data.List (sort, group)
import Data.Ord (comparing)
import Control.Monad (forM_)

mean :: [Double] -> Double
mean xs = sum xs / fromIntegral (length xs)

mode :: [Double] -> [Double]
mode xs = 
    let groups = group (sort xs)
        maxLen = maximum (map length groups)
    in map head (filter ((== maxLen) . length) groups)

median :: [Double] -> Double
median xs = 
    let ys = sort xs
        n = length ys
    in if odd n
       then ys !! (n `div` 2)
       else (ys !! (n `div` 2 - 1) + ys !! (n `div` 2)) / 2

standardDeviation :: [Double] -> Double
standardDeviation xs =
    let m = mean xs
        var = sum [(x - m)^2 | x <- xs] / fromIntegral (length xs)
    in sqrt var

readData :: IO [Double]
readData = do
    putStrLn "Enter the values separated by spaces:"
    line <- getLine
    return (map read (words line))

formatList :: Show a => [a] -> String
formatList = unwords . map show

main :: IO ()
main = do
    values <- readData
    putStrLn $ "Mean: " ++ show (mean values)
    putStrLn $ "Mode: " ++ formatList (mode values)
    putStrLn $ "Median: " ++ show (median values)
    putStrLn $ "Standard deviation: " ++ show (standardDeviation values)
