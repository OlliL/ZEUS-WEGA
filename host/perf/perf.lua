-- perf.lua: the sampler of host/perf/perf.py; it stands behind the control script of the session (mamerun.py, zeus_boot.py) in one autoboot script.
-- It listens to what the CPU writes to the console's SIO: a line "@@B NAME" begins a test, "@@E" ends it. In between it reads the program counter of the
-- CPU at fixed steps of the emulated time. At the end PERF_OUT/NAME.prof has: "time SECONDS", "user COUNT", then "PC COUNT" (hexadecimal, of the
-- kernel), all in the time of the machine, whatever the speed of the host. PERF_* are replaced by perf.py.
local STEP = 0.000997			-- not a divisor of the clock tick (50 or 60 a second): the samples must not run along with it
local cpu = manager.machine.devices["PERF_CPU"]
local pc, fcw = cpu.state["PC"], cpu.state["FCW"]
local line, name, t0, user, hist = "", nil, 0, 0, nil

local function now() return manager.machine.time:as_double() end

local function done()
	local f = io.open("PERF_OUT/" .. name .. ".prof", "w")
	f:write(string.format("time %.4f\nuser %d\n", now() - t0, user))
	for a, n in pairs(hist) do f:write(string.format("%x %d\n", a, n)) end
	f:close()
	name = nil
end

perf_tap = manager.machine.devices["PERF_LISTEN"].spaces["PERF_SPACE"]:install_write_tap(PERF_LO, PERF_HI, "perf", function(offset, data, mask)
	if PERF_WIDE then
		if offset & 0xfffe ~= PERF_PORT & 0xfffe then return end
		if PERF_PORT & 1 == 1 then
			if mask & 0xff == 0 then return end
		else data = data >> 8 end
	elseif offset & 0xff ~= PERF_PORT then return end	-- the upper half is a register of the Z80
	local c = data & 0x7f
	if c == 10 or c == 13 then
		local what, n = line:match("@@([BE]) ?(%w*)$")
		if what == "B" then name, user, hist, t0 = n, 0, {}, now()
		elseif what == "E" and name then done() end
		line = ""
	elseif #line < 80 then line = line .. string.char(c) end
end)

while true do
	emu.wait(STEP)
	if name then
		if fcw.value & 0x4000 == 0 then user = user + 1
		else local a = pc.value; hist[a] = (hist[a] or 0) + 1 end
	end
end
