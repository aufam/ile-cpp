#include <mup/html.h>

std::string ModalHost() {
    using namespace mup::html;

    return div_<(id = "modal-container", aria_live = "polite")>(
        div_<>((class_ = "modal-overlay", hidden),
            section<(class_ = "modal", role = "dialog")>(
                header<(class_ = "modal-head")>(
                    h3<>{"Konfirmasi tindakan"},
                    button<(class_ = "icon-button", type = "button", aria_label = "Tutup dialog", hx_get = "demo/modal/closed", hx_target = "#modal-container", hx_swap = "innerHTML")>{"×"}
                ),
                div_<(class_ = "modal-body")>(
                    p<(class_ = "body-copy")>{"Pastikan detail sudah benar sebelum melanjutkan."}
                ),
                footer<(class_ = "modal-foot")>(
                    button<(class_ = "btn ghost", type = "button", hx_get = "demo/modal/closed", hx_target = "#modal-container", hx_swap = "innerHTML")>{"Kembali"},
                    button<(class_ = "btn primary", type = "button", hx_post = "demo/confirmation/confirm", hx_target = "#modal-container", hx_swap = "innerHTML")>{"Konfirmasi"}
                )
            )
        )
    );
}
