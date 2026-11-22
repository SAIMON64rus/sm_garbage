modded class PlayerBase extends ManBase
{
    override void PlacingStartLocal(ItemBase item)
    {
        super.PlacingStartLocal( item );

        if ( GetGame().IsMultiplayer() && GetGame().IsServer() )
            return;
        
        if ( item )
        {
            //! Capture the real texture HERE, not in the ItemBase constructor: at
            //! construction the model may still report the texture baked into the
            //! .p3d (for hiddenSelectionsTextures items that is not the config one),
            //! and after a cancel the item would be repainted with it.
            if ( !item.IsPlacing )
                item.m_SourceTextureName = item.GetObjectTexture( 0 );

            item.IsPlacing = true;
            item.SetObjectTexture( 0, item.GetVoidTextureName() );
        }
            
    }

    override void PlacingCancelLocal()
    {
        super.PlacingCancelLocal();

        if ( GetGame().IsMultiplayer() && GetGame().IsServer() )
            return;

        ItemBase item = ItemBase.Cast( GetHumanInventory().GetEntityInHands() );
        if ( item && item.IsPlacing )
        {
            item.IsPlacing = false;
            if ( item.m_SourceTextureName != "" )
                item.SetObjectTexture( 0, item.m_SourceTextureName );
        }
    }

    override bool PhysicalPredictiveDropItem( EntityAI entity, bool heavy_item_only = true )
    {
        ItemBase item = ItemBase.Cast( entity );
        
        if ( item && item.IsPlacing && GetItemInHands() == item )
        {
            item.IsPlacing = false;
            if ( item.m_SourceTextureName != "" )
                item.SetObjectTexture( 0, item.m_SourceTextureName );
        }

        return super.PhysicalPredictiveDropItem( entity, heavy_item_only );
    }
}
