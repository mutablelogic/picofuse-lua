-- The chunk is the program, given the arguments after the script's path
local args = {...}
sys.puts("hello, world\n")
sys.puts(#args .. " arguments: " .. table.concat(args, ", ") .. "\n")
