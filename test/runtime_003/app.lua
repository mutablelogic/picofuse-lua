-- An error, from a function the chunk calls
local function divide(a, b)
  if b == 0 then error("divided by zero") end
  return a / b
end

sys.puts("before\n")
divide(1, 0)
sys.puts("not after\n")
