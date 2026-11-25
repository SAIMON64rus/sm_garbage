class sm_GarbageBase: Container_Base
{

	protected bool m_IsOpened;
	protected ref EffectSound m_LidSound;	//!< lid open/close click, client side only
	protected bool m_WasOpen;				//!< previous synced state, used to fire the sound once
	protected bool m_SyncDone;				//!< first sync is the initial state, it must stay silent

    protected string m_SmGarbagePlacementTexture;

    void sm_GarbageBase()
    {
        RegisterNetSyncVariableBool("m_IsOpened");
    }

    override void EEInit()
    {
        super.EEInit();
        if (IsOpen())
            GetInventory().UnlockInventory(HIDE_INV_FROM_SCRIPT);
        else
            GetInventory().LockInventory(HIDE_INV_FROM_SCRIPT);

        UpdateVisualState();
    }

    override void Open()
    {
        m_IsOpened = true;
        SetSynchDirty();
        UpdateVisualState();
        GetInventory().UnlockInventory(HIDE_INV_FROM_SCRIPT);
    }
    
    //! Closing the lid destroys everything inside - the can works as a press.
    override void Close()
    {
        m_IsOpened = false;
        SetSynchDirty();
        UpdateVisualState();
        GetInventory().LockInventory(HIDE_INV_FROM_SCRIPT);
        DeleteCargoContents();
    }

    //! Deletes every item in cargo (nested containers go with their parent), server only.
    void DeleteCargoContents()
    {
        if (!GetGame().IsServer())
            return;

        CargoBase cargo = GetInventory().GetCargo();
        if (!cargo)
            return;

        // collect first, delete afterwards: Delete() is deferred, so the cargo listing
        // must not be re-read while we are removing entries from it
        array<EntityAI> items = new array<EntityAI>;
        int count = cargo.GetItemCount();
        for (int i = 0; i < count; i++)
        {
            EntityAI item = cargo.GetItem(i);
            if (item)
                items.Insert(item);
        }

        count = items.Count();
        for (int j = 0; j < count; j++)
        {
            EntityAI to_delete = items.Get(j);
            if (to_delete && !to_delete.IsSetForDeletion())
                to_delete.Delete();
        }

        items.Clear();
    }

    //! Storage-load variant of Open(): no remote sound and no dirty flag, because
    //! the state arrives together with the entity itself (vanilla Barrel_ColorBase::OpenLoad).
    void OpenLoad()
    {
        m_IsOpened = true;
        UpdateVisualState();
        GetInventory().UnlockInventory(HIDE_INV_FROM_SCRIPT);
    }

    void CloseLoad()
    {
        m_IsOpened = false;
        UpdateVisualState();
        GetInventory().LockInventory(HIDE_INV_FROM_SCRIPT);
    }

    override bool IsOpen()
    {
        return m_IsOpened;
    }

    override void OnStoreSave(ParamsWriteContext ctx)
    {
        super.OnStoreSave(ctx);
        ctx.Write(m_IsOpened);
    }

    override bool OnStoreLoad(ParamsReadContext ctx, int version)
    {
        if (!super.OnStoreLoad(ctx, version))
            return false;

        if (!ctx.Read(m_IsOpened))
            return false;

        if (m_IsOpened)
            OpenLoad();
        else
            CloseLoad();

        return true;
    }

    override void OnVariablesSynchronized()
    {
        super.OnVariablesSynchronized();

        UpdateVisualState();

        // the state change arrives here on the client, so play the sound only once per change;
        // the very first sync carries the initial state (spawn or storage load) and stays silent
        if (m_SyncDone)
        {
            if (IsOpen() && !m_WasOpen)
                PlayLidSound(true);

            if (!IsOpen() && m_WasOpen)
                PlayLidSound(false);
        }

        m_SyncDone = true;
        m_WasOpen = IsOpen();
    }

    //! Vanilla switch click, client side only - same sound and pattern as sm_SolarPanel::PlaySwitchSound.
    void PlayLidSound(bool on)
    {
        if (!GetGame() || ToDelete())
            return;

        if (!(GetGame().IsClient() || !GetGame().IsMultiplayer()))
            return;

        if (on)
            PlaySoundSet(m_LidSound, "spotlight_turn_on_SoundSet", 0, 0);
        else
            PlaySoundSet(m_LidSound, "spotlight_turn_off_SoundSet", 0, 0);
    }

    void UpdateVisualState()
    {
        if (IsOpen())
            SetAnimationPhase("Lid1", 1);
        else
            SetAnimationPhase("Lid1", 0);
    }

     //    -----------------------------------

	override bool IsOneHandedBehaviour() 
    {
        return true;
    }
    
    override bool IsDeployable() 
    {
        return true;
    }

    void ApplyPlacementPreviewTexture()
    {
        if (m_SmGarbagePlacementTexture != "")
            return;

        // Read the applied color after the item has initialized its hidden selections.
        m_SmGarbagePlacementTexture = GetObjectTexture(0);
        if (m_SmGarbagePlacementTexture == "")
            return;

        SetObjectTexture(0, "#(argb,8,8,3)color(0.3,0.3,0.3,0.15,ca)");
    }

    void RestorePlacementTexture()
    {
        if (m_SmGarbagePlacementTexture == "")
            return;

        SetObjectTexture(0, m_SmGarbagePlacementTexture);
        m_SmGarbagePlacementTexture = "";
    }

    override void EEItemLocationChanged(notnull InventoryLocation oldLoc, notnull InventoryLocation newLoc)
    {
        super.EEItemLocationChanged(oldLoc, newLoc);

        if (oldLoc.GetType() == InventoryLocationType.HANDS && newLoc.GetType() != InventoryLocationType.HANDS)
            RestorePlacementTexture();
    }

	override void OnPlacementComplete( Man player, vector position = "0 0 0", vector orientation = "0 0 0" )
	{
		super.OnPlacementComplete( player, position, orientation );
		RestorePlacementTexture();
		
		SetLifetime(3888000);
			
		SetIsPlaceSound( true );
	}

     //    -----------------------------------

	override bool CanPutInCargo( EntityAI parent )
	{
		if ( !super.CanPutInCargo( parent ))
			return false;

		if ( GetNumberOfItems() == 0 && !IsOpen())
			return true;

		return false;
	}

	override bool CanPutIntoHands( EntityAI parent )
	{
		if ( !super.CanPutIntoHands( parent ))
			return false;

		if ( GetNumberOfItems() == 0 && !IsOpen() )
			return true;

		return false;
	}

    override bool CanReleaseCargo(EntityAI cargo)
    {
        return IsOpen();
    }

    override bool CanReceiveItemIntoCargo(EntityAI item)
    {
        return IsOpen();
    }
	
	override bool CanRemoveFromCargo( EntityAI parent )
	{
		return true;
	}

	override bool CanLoadItemIntoCargo( EntityAI item )
	{
		return true;
	}

	override void SetActions()
    {
        super.SetActions();

        AddAction(ActionTogglePlaceObject);
        AddAction(ActionPlaceObject);
		AddAction(ActionCloseOpen);
    } 
};
class sm_GarbageStatic: sm_GarbageBase
{
	override bool CanPutIntoHands( EntityAI parent )
	{
		return false;
	}
    override bool CanPutInCargo(EntityAI parent)
    {
        return false;
    }    
};
class sm_GarbageRed: sm_GarbageBase{};
class sm_GarbageGreen: sm_GarbageBase{};
class sm_GarbageYellow: sm_GarbageBase{};
class sm_GarbageBrown: sm_GarbageBase{};
class sm_GarbageRedStatic: sm_GarbageStatic{};
class sm_GarbageGreenStatic: sm_GarbageStatic{};
class sm_GarbageYellowStatic: sm_GarbageStatic{};
class sm_GarbageBrownStatic: sm_GarbageStatic{};
