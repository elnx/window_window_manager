class RSShadowSurfaceNodeWrapper {
public:
    explicit RSShadowSurfaceNodeWrapper(std::shared_ptr<RSSurfaceNode> surfaceNode) : surfaceNode_(surfaceNode)
    {
        if (surfaceNode_ != nullptr) {
            shadowSurfaceNode_ = surfaceNode_->CreateShadowSurfaceNode();
        }
    }

    RSShadowSurfaceNodeWrapper(std::shared_ptr<RSSurfaceNode> surfaceNode,
                               std::shared_ptr<RSSurfaceNode> shadowSurfaceNode)
        : surfaceNode_(surfaceNode), shadowSurfaceNode_(shadowSurfaceNode)
    {
    }

    std::shared_ptr<RSSurfaceNode> GetShadowSurfaceNode() const
    {
        return shadowSurfaceNode_;
    }

    std::shared_ptr<RSUIContext> GetRSUIContext() const
    {
        return shadowSurfaceNode_ != nullptr ? shadowSurfaceNode_->GetRSUIContext() : nullptr;
    }

    void SetBounds(float posX, float posY, float width, float height);
    void SetFrame(float posX, float posY, float width, float height);

private:
    // Original surface node
    std::shared_ptr<RSSurfaceNode> surfaceNode_;

    // Shadow surface node
    std::shared_ptr<RSSurfaceNode> shadowSurfaceNode_;
    std::shared_ptr<RSBoundsModifierImpl> boundsModifier_;
    std::shared_ptr<RSFrameModifierImpl> frameModifier_;
};