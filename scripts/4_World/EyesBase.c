modded class PlayerBase extends ManBase
{
    protected sm_GarbageBase m_SmGarbagePlacementPreview;

    override void PlacingStartLocal(ItemBase item)
    {
        super.PlacingStartLocal(item);

        if (GetGame().IsMultiplayer() && GetGame().IsServer())
            return;

        sm_GarbageBase garbage = sm_GarbageBase.Cast(item);
        if (m_SmGarbagePlacementPreview && m_SmGarbagePlacementPreview != garbage)
            m_SmGarbagePlacementPreview.RestorePlacementTexture();

        m_SmGarbagePlacementPreview = garbage;
        if (garbage)
            garbage.ApplyPlacementPreviewTexture();
    }

    override void PlacingCancelLocal()
    {
        super.PlacingCancelLocal();

        if (m_SmGarbagePlacementPreview)
            m_SmGarbagePlacementPreview.RestorePlacementTexture();

        m_SmGarbagePlacementPreview = null;
    }
}
