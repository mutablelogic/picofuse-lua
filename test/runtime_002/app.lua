-- What a script gets: string, table, math, utf8 and coroutines, and print()
local words = {}
for word in string.gmatch("the quick brown fox", "%a+") do
  table.insert(words, word:upper())
end
print(table.concat(words, " "), #words)
print(string.format("%.3f", math.pi), math.maxinteger > 0, 7 // 2)
print(utf8.char(72, 105), utf8.len("h\u{e9}llo"))

local counter = coroutine.wrap(function()
  for i = 1, 3 do coroutine.yield(i * i) end
end)
print(counter(), counter(), counter())

-- And not io, os, package or debug, as picofuse is the system
print(io, os, package, debug)
