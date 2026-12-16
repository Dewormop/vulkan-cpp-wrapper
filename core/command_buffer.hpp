class CommandBuffer {
    VkCommandBuffer command_buffer = nullptr;
    public:
    constexpr CommandBuffer() {}
    constexpr CommandBuffer(VkCommandBuffer command_buffer) { this->command_buffer = command_buffer; }

    inline Result begin();
    inline Result end();

    constexpr VkCommandBuffer* get_data() { return &this->command_buffer; }
    constexpr operator VkCommandBuffer()  { return this->command_buffer;  }

    constexpr bool is_valid()   const { return !this->is_invalid(); }
    constexpr bool is_invalid() const { return this->command_buffer == nullptr; }
};

Result CommandBuffer::begin() {
    VkCommandBufferBeginInfo begin_info {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
    };

    Result result = vkBeginCommandBuffer(this->command_buffer, &begin_info);

    if constexpr (!unsafe_check) if (result.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("COMMAND BUFFER", "FAILED TO BEGIN [ ERROR: {} ]", result.get_name());
        return result;
    }

    return Error::Success;
}

Result CommandBuffer::end() {
    Result result = vkEndCommandBuffer(this->command_buffer);

    if constexpr (!unsafe_check) if (result.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("COMMAND BUFFER", "FAILED TO END [ ERROR: {} ]", result.get_name());
        return result;
    }

    return Error::Success;
}

template<u32 count>
class CommandBuffers {
    std::array<CommandBuffer, count> command_buffers {};
    Queue*                           p_queue = nullptr;
    public:
    Result create(Queue&);

    constexpr CommandBuffers() {}
    ~CommandBuffers();

    constexpr CommandBuffers(CommandBuffers&&)   noexcept;
    constexpr void operator = (CommandBuffers&&) noexcept;

    constexpr CommandBuffer& operator [] (u32 index);

    constexpr bool is_valid()   const { return !this->is_invalid(); };
    constexpr bool is_invalid() const { return this->p_queue == nullptr; }

    constexpr Queue& get_queue() { return *this->p_queue; }

    constexpr void reset_items();
};

template<u32 count>
constexpr void CommandBuffers<count>::reset_items() {
    this->command_buffers.fill({});
    this->p_queue = nullptr;
}

template<u32 count>
CommandBuffers<count>::~CommandBuffers() {
    if (this->is_valid()) {
        vkFreeCommandBuffers(this->get_queue().get_device(), this->get_queue().command_pool, count, reinterpret_cast<VkCommandBuffer*>(this->command_buffers.data()));

        this->reset_items();

    } else if constexpr (!unsafe_log) logger.warning("COMMAND BUFFERS-ARRAY", "NON-VALID OBJECT CALLED DESTRUCTOR");
}

template<u32 count>
constexpr CommandBuffers<count>::CommandBuffers(CommandBuffers&& command_buffers) noexcept {
    this->command_buffers = std::move(command_buffers.command_buffers);
    this->p_queue         = command_buffers.p_queue;

    command_buffers.reset_items();
}

template<u32 count>
constexpr void CommandBuffers<count>::operator = (CommandBuffers&& command_buffers) noexcept {
    this->command_buffers = std::move(command_buffers.command_buffers);
    this->p_queue         = command_buffers.p_queue;

    command_buffers.reset_items();
}

template<u32 count>
Result CommandBuffers<count>::create(Queue& queue) {
    if constexpr (!unsafe_check) if (queue.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("COMMAND BUFFERS-ARRAY", "TO FUNCTION \"create\" PASSED INVALID QUEUE");
        return Error::InvalidQueue;
    }

    this->p_queue = &queue;

    VkCommandBufferAllocateInfo allocate_info {
        .sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool        = queue.command_pool,
        .level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = count
    };

    Result result = vkAllocateCommandBuffers(queue.get_device(), &allocate_info, reinterpret_cast<VkCommandBuffer*>(this->command_buffers.data()));

    if constexpr (!unsafe_check) if (result.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("COMMAND BUFFERS-ARRAY", "FAILED TO CREATE [ ERROR: {} ]", result.get_name());
        this->reset_items();
    }

    return result;
}

template<u32 count>
constexpr CommandBuffer& CommandBuffers<count>::operator [] (u32 index) {
    if constexpr (!unsafe_check && !unsafe_log)
        if (index >= this->command_buffers.size()) logger.warning("COMMAND BUFFERS-ARRAY", "INDEX OUT OF BOUNCE [ INDEX: {}, SIZE: {} ]", index, this->command_buffers.size());

    return this->command_buffers[index];
}

template<>
class CommandBuffers<0> {
    std::vector<CommandBuffer> command_buffers;
    Queue*                     p_queue = nullptr;
    public:
    Result create(Queue&, u32 count);

    constexpr CommandBuffers() {}
    ~CommandBuffers();

    constexpr CommandBuffers(CommandBuffers&&)   noexcept;
    constexpr void operator = (CommandBuffers&&) noexcept;

    constexpr CommandBuffer& operator [] (u32 index);

    constexpr bool is_valid()   const { return !this->is_invalid(); }
    constexpr bool is_invalid() const { return this->p_queue == nullptr; }

    constexpr Queue& get_queue() { return *this->p_queue; }

    constexpr void reset_items();
};

constexpr void CommandBuffers<0>::reset_items() {
    this->command_buffers.clear();
    this->p_queue = nullptr;
}

CommandBuffers<0>::~CommandBuffers() {
    if (this->is_valid()) {
        vkFreeCommandBuffers(this->get_queue().get_device(), this->get_queue().command_pool, static_cast<u32>(this->command_buffers.size()), reinterpret_cast<VkCommandBuffer*>(this->command_buffers.data()));

        this->reset_items();

    } else if constexpr (!unsafe_log) logger.warning("COMMAND BUFFERS-VECTOR", "NON VALID OBJECT CALLED DESTRUCTOR");
}

constexpr CommandBuffers<0>::CommandBuffers(CommandBuffers&& command_buffers) noexcept {
    this->command_buffers = std::move(command_buffers.command_buffers);
    this->p_queue         = command_buffers.p_queue;

    command_buffers.reset_items();
}

constexpr void CommandBuffers<0>::operator = (CommandBuffers&& command_buffers) noexcept {
    this->command_buffers = std::move(command_buffers.command_buffers);
    this->p_queue         = command_buffers.p_queue;

    command_buffers.reset_items();
}

Result CommandBuffers<0>::create(Queue& queue, u32 count) {
    if constexpr (!unsafe_check) if (queue.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("COMMAND BUFFERS-VECTOR", "TO FUNCTION \"create\" PASSED INVALID QUEUE");
        return Error::InvalidQueue;
    }

    this->p_queue = &queue;
    this->command_buffers.resize(count);

    VkCommandBufferAllocateInfo allocate_info {
        .sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool        = queue.command_pool,
        .level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = count
    };

    Result result = vkAllocateCommandBuffers(queue.get_device(), &allocate_info, reinterpret_cast<VkCommandBuffer*>(this->command_buffers.data()));

    if constexpr (!unsafe_check) if (result.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("COMMAND BUFFERS-VECTOR", "FAILED TO CREATE [ ERROR: {} ]", result.get_name());
        this->reset_items();
    }

    return result;
}

constexpr CommandBuffer& CommandBuffers<0>::operator [] (u32 index) {
    if constexpr (!unsafe_check && !unsafe_log)
        if (index >= this->command_buffers.size()) logger.warning("COMMAND BUFFERS-VECTOR", "INDEX OUT OF BOUNCE [ INDEX: {}, SIZE: {} ]", index, this->command_buffers.size());

    return this->command_buffers[index];
}