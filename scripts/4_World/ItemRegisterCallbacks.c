modded class ModItemRegisterCallbacks
{
	override void RegisterOneHanded( DayZPlayerType pType, DayzPlayerItemBehaviorCfg pBehavior )
	{
        super.RegisterOneHanded( pType, pBehavior );  
	}

	override void RegisterHeavy( DayZPlayerType pType, DayzPlayerItemBehaviorCfg pBehavior )
	{
        super.RegisterHeavy( pType, pBehavior );  

        //! Carried exactly like the vanilla 55-gallon barrel (Barrel_ColorBase,
        //! dayzplayercfgbase.c) - same workspace, same heavy behaviour, same pose.
        pType.AddItemInHandsProfileIK("sm_GarbageBase", "dz/anims/workspaces/player/player_main/player_main_heavy.asi", pBehavior, "dz/anims/anm/player/ik/heavy/55galDrum.anm");
	}
};
