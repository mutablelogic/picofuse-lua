-- An error in app_started(), from a function it calls
local function divide(a, b)
  if b == 0 then error("divided by zero") end
  return a / b
end

function app_started()
  sys.puts("before\n")
  divide(1, 0)
  sys.puts("not after\n")
end
