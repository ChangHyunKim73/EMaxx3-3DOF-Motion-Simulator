package.path = package.path..";./script/?.lua;"

require ("luarun_wx")

value = ask("Current Value : 10","10","Enter the height")

wx.wxMessageBox("Current Value is ".. value , "Value", wx.wxOK + wx.wxCENTRE, wx.NULL)
--MessageBox("Value",value,0)

-- IDs of the controls in the dialog
ID_STEP1        = 1
ID_STEP2        = 2
ID_STEP3        = 3
ID_STEP4        = 4
ID_ABOUT_BUTTON = 5
ID_CLOSE_BUTTON = 6
ID__MAX         = 7 -- max of our window ids

-- Create the dialog, there's no reason why we couldn't use a wxFrame and
-- a frame would probably be a better choice.
dialog = wx.wxDialog(wx.NULL, wx.wxID_ANY, "Process Step",
                     wx.wxDefaultPosition, wx.wxDefaultSize)

-- Create a wxPanel to contain all the buttons. It's a good idea to always
-- create a single child window for top level windows (frames, dialogs) since
-- by default the top level window will want to expand the child to fill the
-- whole client area. The wxPanel also gives us keyboard navigation with TAB key.
panel = wx.wxPanel(dialog, wx.wxID_ANY)

-- Layout all the buttons using wxSizers
local mainSizer = wx.wxBoxSizer(wx.wxVERTICAL)

local staticBox      = wx.wxStaticBox(panel, wx.wxID_ANY, "Current Process Steps")
local staticBoxSizer = wx.wxStaticBoxSizer(staticBox, wx.wxVERTICAL)
local flexGridSizer  = wx.wxFlexGridSizer( 3, 2, 0, 0 )
flexGridSizer:AddGrowableCol(1, 0)

--[[ Make a function to reduce the amount of duplicate code.
function AddConverterControl(name_string, button_text, textCtrlID, buttonID)
    local staticText = wx.wxStaticText( panel, wx.wxID_ANY, name_string)
    local textCtrl   = wx.wxTextCtrl( panel, textCtrlID, "000000.00000", wx.wxDefaultPosition, wx.wxDefaultSize, wx.wxTE_PROCESS_ENTER )
    local button     = wx.wxButton( panel, buttonID, button_text)
    flexGridSizer:Add( staticText, 0, wx.wxALIGN_CENTER_VERTICAL+wx.wxALL, 5 )
    flexGridSizer:Add( textCtrl,   0, wx.wxGROW+wx.wxALIGN_CENTER+wx.wxALL, 5 )
    flexGridSizer:Add( button,     0, wx.wxGROW+wx.wxALIGN_CENTER+wx.wxALL, 5 )

    return textCtrl
end

celsiusTextCtrl    = AddConverterControl("Celsius",    "From &Celsius",    ID_CELSIUS_TEXTCTRL,    ID_CELSIUS_BUTTON)
kelvinTextCtrl     = AddConverterControl("Kelvin",     "From &Kelvin",     ID_KELVIN_TEXTCTRL,     ID_KELVIN_BUTTON)
fahrenheitTextCtrl = AddConverterControl("Fahrenheit", "From &Fahrenheit", ID_FAHRENHEIT_TEXTCTRL, ID_FAHRENHEIT_BUTTON)
rankineTextCtrl    = AddConverterControl("Rankine",    "From &Rankine",    ID_RANKINE_TEXTCTRL,    ID_RANKINE_BUTTON)
--]] 

function AddConverterControl(name_string, step_string, stepID)
    local staticText = wx.wxStaticText( panel, wx.wxID_ANY, name_string)
    local staticText_step = wx.wxStaticText( panel, stepID, step_string)

    flexGridSizer:Add( staticText, 0, wx.wxALIGN_CENTER_VERTICAL+wx.wxALL, 5 )
    flexGridSizer:Add( staticText_step, 0, wx.wxALIGN_CENTER_VERTICAL+wx.wxALL, 5 )
    
    return staticText_step
end


stepCtrl1    = AddConverterControl("¡Ü Step1 : ",  tostring(Proc_GetStateInteger(0)) , ID_STEP1)
stepCtrl2    = AddConverterControl("¡Ü Step2 : ",  tostring(Proc_GetStateInteger(1)) , ID_STEP2)
stepCtrl3    = AddConverterControl("¡Ü Step3 : ",  tostring(Proc_GetStateInteger(2)) , ID_STEP3)
stepCtrl4    = AddConverterControl("¡Ü Step4 : ",  tostring(Proc_GetStateInteger(3)) , ID_STEP4)

staticBoxSizer:Add( flexGridSizer,  0, wx.wxGROW+wx.wxALIGN_CENTER+wx.wxALL, 5 )
mainSizer:Add(      staticBoxSizer, 1, wx.wxGROW+wx.wxALIGN_CENTER+wx.wxALL, 5 )

local buttonSizer = wx.wxBoxSizer( wx.wxHORIZONTAL )
local aboutButton = wx.wxButton( panel, ID_ABOUT_BUTTON, "&About")
local closeButton = wx.wxButton( panel, ID_CLOSE_BUTTON, "E&xit")
buttonSizer:Add( aboutButton, 0, wx.wxALIGN_CENTER+wx.wxALL, 5 )
buttonSizer:Add( closeButton, 0, wx.wxALIGN_CENTER+wx.wxALL, 5 )
mainSizer:Add(    buttonSizer, 0, wx.wxALIGN_CENTER+wx.wxALL, 5 )

panel:SetSizer( mainSizer )
mainSizer:SetSizeHints( dialog )



timer = wx.wxTimer(panel)
panel:Connect(wx.wxEVT_TIMER,
    function (event)
        stepCtrl1:SetLabel(tostring(Proc_GetStateInteger(0)))
        stepCtrl2:SetLabel(tostring(Proc_GetStateInteger(1)))
        stepCtrl3:SetLabel(tostring(Proc_GetStateInteger(2)))
        --stepCtrl4:SetLabel(tostring(Proc_GetStateInteger(3)))
        stepCtrl4:SetLabel(tostring(os.clock() * 1000))
    end)

timer:Start(50)

-- ---------------------------------------------------------------------------
-- Attach an event handler to the Close button
dialog:Connect(ID_CLOSE_BUTTON, wx.wxEVT_COMMAND_BUTTON_CLICKED,
    function(event) 
        EndScript()
        dialog:Destroy() end)

dialog:Connect(wx.wxEVT_CLOSE_WINDOW,
    function (event)
        EndScript()
        dialog:Destroy()
        event:Skip()
    end)

-- ---------------------------------------------------------------------------
-- Attach an event handler to the About button
dialog:Connect(ID_ABOUT_BUTTON, wx.wxEVT_COMMAND_BUTTON_CLICKED,
    function(event)
        wx.wxMessageBox("Based on the C++ version by Marco Ghislanzoni.\n"..
                        wxlua.wxLUA_VERSION_STRING.." built with "..wx.wxVERSION_STRING,
                        "About wxLua Temperature Converter",
                        wx.wxOK + wx.wxICON_INFORMATION,
                        dialog)
    end)


-- ---------------------------------------------------------------------------
-- Centre the dialog on the screen
dialog:Centre()
-- Show the dialog
dialog:Show(true)

-- Call wx.wxGetApp():MainLoop() last to start the wxWidgets event loop,
-- otherwise the wxLua program will exit immediately.
-- Does nothing if running from wxLua, wxLuaFreeze, or wxLuaEdit since the
-- MainLoop is already running or will be started by the C++ program.
wx.wxGetApp():MainLoop()
