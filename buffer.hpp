void Socket::Buffer::allocate(Size size) {
    this->size   = size;
    this->p_data = ::operator new(this->size);
}

void Socket::Buffer::allocate(Size size, const void* p_data)  {
    this->allocate(size);

    std::memcpy(this->p_data, p_data, this->size);
}

void Socket::Buffer::deallocate() {
    if (this->is_valid()) {
        ::operator delete(this->p_data);

        this->size   = 0;
        this->p_data = nullptr;
    }
}

Socket::Buffer::~Buffer() {
    if (this->is_valid()) this->deallocate();
}

Socket::Buffer::Buffer(Buffer&& buffer) noexcept {
    this->size   = buffer.size;
    this->p_data = buffer.p_data;

    buffer.size   = 0;
    buffer.p_data = nullptr;
}

void Socket::Buffer::operator = (Buffer&& buffer) noexcept {
    this->size   = buffer.size;
    this->p_data = buffer.p_data;

    buffer.size   = 0;
    buffer.p_data = nullptr;
}