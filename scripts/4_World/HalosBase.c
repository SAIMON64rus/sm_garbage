modded class ItemBase
{
    string m_SourceTextureName;
    string m_VoidTextureName;

    bool IsPlacing;

    void ItemBase()
    {
        //! Do NOT read GetObjectTexture(0) here. At construction the model can still
        //! report the texture baked into the .p3d, while the real one comes from
        //! hiddenSelectionsTextures in the config. The texture is captured in
        //! PlayerBase::PlacingStartLocal, right before it is swapped for the ghost.
        m_SourceTextureName = "";
        m_VoidTextureName = "#(argb,8,8,3)color(0.3,0.3,0.3,0.15,ca)";

        IsPlacing = false;
    }

    string GetSourceTextureName()
    {
        return m_SourceTextureName;
    }

    string GetVoidTextureName()
    {
        return m_VoidTextureName;
    }

    override void EECargoIn( EntityAI item )
    {
        super.EECargoIn( item );

        ItemBase it = ItemBase.Cast( item );
        if ( it && it.IsPlacing )
        {
            it.IsPlacing = false;
            if ( it.m_SourceTextureName != "" )
                it.SetObjectTexture( 0, it.m_SourceTextureName );
        } 
    }

    override void OnWasAttached( EntityAI parent, int slot_id )
    {
        super.OnWasAttached( parent, slot_id );

        if ( IsPlacing )
        {
            IsPlacing = false;
            if ( m_SourceTextureName != "" )
                SetObjectTexture( 0, m_SourceTextureName );
        }
    }

    override void OnPlacementComplete( Man player, vector position = "0 0 0", vector orientation = "0 0 0" )
    {
        super.OnPlacementComplete( player, position, orientation );
        
        if ( GetGame().IsMultiplayer() && GetGame().IsServer() )
            return;

        //! m_SourceTextureName is empty when placement never went through PlacingStartLocal,
        //! writing "" here would reset the texture to the one baked into the model
        if ( m_SourceTextureName != "" && GetObjectTexture( 0 ) != m_SourceTextureName )
        {
            SetObjectTexture( 0, m_SourceTextureName );
            IsPlacing = false;
        }
    }
}
