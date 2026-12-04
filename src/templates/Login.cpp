module;

#include <mup/html.h>

module ile.templates;

std::string templates::Login() {
    using namespace mup::html;

    return div_<(id = "login-root", class_ = "login-wrap")>(div_<(class_ = "login-card")>(

        div_<(class_ = "login-brand")>(
            img<(src = "favicon.png", alt = "ILE")>,

            h1<>("ILE"),
            p<>("I Love Emas · Operasional Cabang")
        ),

        h2<(class_ = "login-title")>("Masuk ke akun Anda"),

        p<(class_ = "login-subtitle")>("Gunakan identitas karyawan untuk melanjutkan."),

        LoginError(""),

        form<(id = "login-form", class_ = "login-form", hx_post = "login")>(
            div_<(class_ = "field")>(
                label<(for_ = "login-identity")>{
                    "Nama / ID karyawan",
                },
                input<(
                    id           = "login-identity",
                    class_       = "input",
                    type         = "text",
                    name_        = "identity",
                    autocomplete = "username",
                    placeholder  = "Nama atau ID karyawan",
                    required
                )>
            ),
            div_<(class_ = "field")>(
                label<(for_ = "login-password")>{
                    "Password",
                },
                input<(
                    id           = "login-password",
                    class_       = "input",
                    type         = "password",
                    name_        = "password",
                    autocomplete = "current-password",
                    required,
                    placeholder = "Masukkan password"
                )>
            ),
            button<(class_ = "btn primary block lg", type = "submit")>{
                "Masuk",
            }
        ),

        p<(class_ = "login-demo-hint")>{
            "Akun demo: EMP-018, EMP-001, atau EMP-100 · Password: ile-demo", // TODO
        }
    ));
}

std::string templates::LoginError(std::string content, bool swap) {
    using namespace mup::html;

    return div_<(id = "login-error", class_ = "form-error")>{
        (hidden = content.empty(), hx_swap_oob = swap),
        std::move(content),
    };
}
