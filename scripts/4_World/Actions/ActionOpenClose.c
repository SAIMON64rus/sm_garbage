class ActionCloseOpen: ActionInteractBase
{
	void ActionCloseOpen()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_OPENDOORFW;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
		m_HUDCursorIcon = CursorIcons.CloseDoors;
	}

	override void CreateConditionComponents() 
	{
		m_ConditionItem = new CCINone;
		m_ConditionTarget = new CCTNone;
	}

	override string GetText()
	{
		return m_Text;
	}
	
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target) return false;
	    //BarrelAllin_Base allin = BarrelAllin_Base.Cast(target.GetObject());
		sm_GarbageBase trashcan = sm_GarbageBase.Cast(target.GetObject());
		
	    //if (!allin && !ammo && !armor) return false;
		if (!trashcan) return false;
		
	    //if ((allin && allin.IsOpen()) || (ammo && ammo.IsOpen()) || (armor && armor.IsOpen())) 
		if ((trashcan && trashcan.IsOpen()))
			
		{
			m_Text = "#close";
		} 
		else 
		{
			m_Text = "#open";
		}
	
		return true;
	}

	override void OnStartServer(ActionData action_data)
	{
		ItemBase building = ItemBase.Cast(action_data.m_Target.GetObject());
		if (!building) return;
	
		if (building.IsOpen())
			building.Close();
		else
			building.Open();
	}	
};