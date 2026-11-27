Continue improving the existing application. Before making changes, review the current implementation, `README.md`, `attendance.md` and `demo/API_CONTRACT.md` to understand the existing architecture, features, mock backend, and API conventions.

This iteration introduces improvements to role-based access control, attendance and performance monitoring, voice recording, and jewelry presentation.

## 1. Simplify the Role and Permission System

There must be exactly **three roles** throughout the application:

- Branch Staff
- Branch Leader
- Management

Do not introduce additional roles or unnecessary permission levels.

### Branch Staff
- Must be assigned to exactly one branch office.
- Can only access data belonging to their assigned branch.
- Is one of the primary roles responsible for presenting products to customers.
- Can view their own attendance history and performance.
- Cannot register, transfer, or delete employees.
- Cannot modify prices.

### Branch Leader
- Must be assigned to exactly one branch office.
- Can access branch-level information and operations.
- Is also one of the primary roles responsible for presenting products to customers.
- Can manage and monitor Branch Staff belonging to their assigned branch.
- Can view their own attendance and the attendance of their branch staff.
- Can view their own performance and the performance of their branch staff.
- Can update product prices, but **only for their assigned branch office**.
- Cannot modify prices belonging to other branches.
- Cannot register, transfer, or delete employees.

### Management
- Has company-wide access to all branches and employees.
- Can register new Branch Staff and Branch Leaders.
- Can transfer employees between branch offices.
- Can delete Branch Staff and Branch Leaders.
- Can manage branch assignments.
- Can view attendance records for all employees, including Branch Staff, Branch Leaders, and Management themselves.
- Can view performance records for all employees across all branches.
- Can update prices for all branches.
- Can oversee company-wide operations.

### Permission Summary

| Feature | Branch Staff | Branch Leader | Management |
|---|---|---|---|
| Branch assignment | Own branch | Own branch | All branches |
| Present to customers | Yes | Yes | No primary presentation role |
| View attendance | Own | Own + branch staff | All employees, including management |
| View performance | Own | Own + branch staff | All employees |
| Update prices | No | Own branch only | All branches |
| Register employees | No | No | Yes |
| Transfer employees | No | No | Yes |
| Delete employees | No | No | Yes |
| Manage branch assignments | No | No | Yes |

Ensure these restrictions are enforced in both the frontend and mocked backend, not just by hiding UI elements.

## 2. Attendance and Performance Monitoring

Improve the attendance and performance pages with role-based visibility.

### Attendance visibility

- Branch Staff: Can only see their own attendance.
- Branch Leader: Can see their own attendance and the attendance of Branch Staff in their assigned branch.
- Management: Can see attendance for every employee across all branches, including Management employees.

### Monthly Calendar Attendance View

Replace or supplement the existing attendance table with a monthly calendar interface.

Requirements:
- Display attendance in a traditional monthly calendar layout.
- Each day should have a visual attendance indicator:
  - <span style="color:green">Green check mark (✓)</span>: Attendance recorded successfully.
  - <span style="color:red">Red cross (✕)</span>: Absent or missing attendance.
- Days without applicable attendance records should be visually distinguished from absent days.
- Clicking a day should open its attendance details in a modal or drawer.
- Display relevant information, such as:
  - Check-in time.
  - Check-out time.
  - Attendance status.
  - Notes or remarks.
  - Any additional attendance events, if applicable.
- Allow users to navigate between months.
- Management should be able to filter by branch, employee, and role.
- Branch Leaders should only be able to filter employees within their assigned branch.
- Branch Staff should not be able to browse other employees' records.

### Performance Monitoring

Apply the same visibility restrictions to performance data:

- Branch Staff: Own performance only.
- Branch Leader: Own performance and Branch Staff performance within their branch.
- Management: Company-wide performance across all branches and roles.

Keep the existing performance metrics where possible. Improve the presentation and filtering UI if necessary.

## 3. Product Price Catalog

Use the following price catalog as the reference data for the application's product pricing functionality.

The data is extracted from the supplied reference image. Use these values as initial mock/demo prices, not as claims of live market prices.

All monetary values use Indonesian Rupiah (IDR). Preserve the original price formatting and units.

### 3.1 Gold Bar Prices

| Type | Price (IDR) / g | Information |
|---|---:|---|
| LM Certi (2026) | 2.465.636 | LM Certi tahun 2026 |
| LM Certi (2024–2025) | 2.325.636 | LM Certi tahun 2024–2025 |
| LM Certi (2021–2023) | 2.305.636 | LM Certi tahun 2021–2023 |
| LM Certi (2018–2020) | 2.295.636 | LM Certi tahun 2018–2020 |
| LM Retro | 2.280.636 | LM Retro tahun 2015 ke atas |
| UBS | 2.270.636 | UBS dengan logo terbaru |
| Gold Bar (99.9%) | 2.255.636 | |
| Gold Bar (99%) | 2.245.636 | |

Note: The condition of the physical item affects its purchase price.

### 3.2 Gold Jewelry Purchase Prices

| Carat | Gold Purity | Price (IDR) / g |
|---|---:|---:|
| K24 | 99.9% | 2.245.636 |
| K24 | 99% | 2.235.636 |
| K23 | | 1.949.000 |
| K22 | | 1.863.553 |
| K21 | | 1.780.141 |
| K20 | | 1.694.694 |
| K19 | | 1.609.248 |
| K18 | | 1.525.835 |
| K17 | | 1.440.388 |
| K16 | | 1.354.942 |
| K15 | | 1.271.529 |
| K14 | | 1.186.083 |
| K13 | | 1.100.636 |
| K12 | | 1.017.223 |
| K11 | | 931.777 |
| K10 | | 846.330 |
| K9 | | 762.918 |
| K8 | | 677.471 |
| K7 | | 592.024 |
| K6 | | 508.612 |
| K5 | | 423.165 |
| K4 | | 337.718 |
| K3 | | 254.306 |
| K2 | | 168.859 |

### 3.3 Other Precious Metal Prices

| Metal | Category | Price (IDR) | Unit |
|---|---|---:|---|
| Silver | Silver Ingot | 29.435 | /g |
| Silver | High | 25.230 | /g |
| Silver | Low | 20.184 | /g |
| Platinum | High | 702.661 | /g |
| Platinum | Low | 562.129 | /g |
| Palladium | High | 468.441 | /g |
| Palladium | Low | 327.908 | /g |
| Rhodium | High | 1.873.762 | /g |
| Rhodium | Low | 1.733.230 | /g |
| Iridium | High | 1.311.633 | /g |
| Iridium | Low | 1.171.101 | /g |
| Ruthenium | High | 120.000 | /g |
| Ruthenium | Low | 102.000 | /g |
| Tantalum | | 1.600.000 | /kg |

### 3.4 Selling Prices (Harga Kami Jual)

| Material | Price (IDR) / g |
|---|---:|
| Gold Material | 2.375.636 |
| Silver Material | 33.640 |

### Price Management Requirements

- Treat the catalog above as the initial default mock data.
- Each branch office should have its own price configuration.
- Branch Leaders can modify prices only within their assigned branch.
- Management can modify prices across all branches.
- Price updates should be persisted in the mocked backend.
- Include an updated-at timestamp and the identity of the user who made the modification.
- Make it possible to compare prices between branches for Management.
- Display the applicable branch's prices in customer presentation mode.
- Clearly distinguish purchase prices (Harga Kami Beli) from selling prices (Harga Kami Jual).
- Support future expansion of product types and pricing categories without hardcoding the UI around the current catalog.

## 4. Voice Recording Improvements

Improve the voice recording experience, particularly for Branch Staff who use it while interacting with customers.

### Floating Recording Controls

The recording controls should remain easily accessible while the employee is presenting products.

Requirements:
- Make the pause/resume and stop recording controls floating.
- Keep them visible and accessible without requiring the employee to scroll or navigate away from the presentation.
- Use a compact floating control panel that does not obstruct important product information.
- Clearly indicate whether recording is active, paused, or stopped.
- Provide visual feedback for recording duration.

### Floating Live Transcription

Add a floating live transcription component alongside the recording controls.

Requirements:
- Show transcription progressively as words or short contextual phrases are recognized.
- Do not display excessively long blocks of text.
- Keep only a short, recent portion of the transcription visible.
- Update the transcription continuously during recording.
- Make it visually clear that the text represents live transcription.

### Mock Demo Behavior

This is a frontend-only application with a mocked backend, so actual speech recognition is not required.

Simulate live transcription using randomly generated words or short natural-sounding phrases at realistic intervals.

The demo should:
- Generate different transcription content during recording.
- Stop generating text when paused or stopped.
- Resume generating text when recording resumes.
- Display a realistic recording state and elapsed time.
- Behave consistently with the mocked recording lifecycle.

Do not make the simulation look like a static prerecorded transcript.

## 5. Customer Presentation Mode: Jewelry Images and Measurements

The application must support presenting multiple jewelry items to customers.

Currently, a jewelry item may have multiple images, including measurement images. Improve the presentation experience to support this properly.

### Multiple Images Per Jewelry Item

- Each jewelry item can have multiple images.
- Add a slider or carousel to navigate between images of the same item.
- Provide clear previous/next controls and image indicators.
- Make the image large enough for customers to inspect the jewelry.
- Support multiple jewelry items in the same presentation.
- Ensure changing jewelry items resets or appropriately updates the image slider.

### Measurement Images

Jewelry measurement images are important product information and must be displayed in both presentation destinations.

Requirements:
- Show measurement images alongside regular product images in customer presentation mode.
- Make it clear which images are regular product photos and which are measurement/reference images.
- Allow users to navigate between all available images for the selected item.
- Ensure measurement images are not omitted from the shared presentation.

### Shared QR Code Presentation

The application already supports sharing a presentation through a QR code or shared link.

Extend this functionality so that:
- Shared presentation pages display all images associated with each jewelry item.
- Measurement images are also available.
- The customer can navigate through the images independently.
- The shared page preserves the same relevant product information as the employee's presentation.
- The shared page remains accessible without requiring the customer to log in, if that is how the existing sharing flow works.
- Ensure the shared presentation uses the same product image data as the original presentation rather than a separate hardcoded mockup.

## 6. API and Mock Backend Updates

These changes may require substantial API and mock backend modifications.

You are free to add, modify, or reorganize mock API endpoints and service functions as needed.

Requirements:
- Implement role-based authorization consistently.
- Enforce branch-level data isolation.
- Support employee registration, transfer, and deletion.
- Support branch-specific price management.
- Support attendance and performance queries with role-based filtering.
- Support attendance notes and monthly calendar data.
- Support voice recording state and mock live transcription.
- Support multiple product images, including measurement images.
- Ensure shared QR code presentations return the complete product image collection.
- Persist mock data appropriately across navigation and browser refreshes.
- Keep frontend components separate from mock backend logic.
- Avoid duplicating business rules across multiple UI components.

### API Contract Documentation

**You must update `demo/API_CONTRACT.md` to reflect all API changes.**

Document:
- New and modified endpoints.
- Request and response structures.
- Authentication and role information.
- Permission restrictions for each role.
- Branch assignment and data isolation rules.
- Price management operations.
- Attendance and performance queries.
- Attendance notes.
- Voice recording and transcription simulation, if exposed through the API.
- Product image and measurement image structures.
- Shared presentation/QR code response structures.
- Relevant error responses and validation rules.

Ensure the documentation accurately reflects the implemented mock backend. Do not document endpoints or behavior that have not actually been implemented.

## 7. General Implementation Guidelines

- Maintain the existing application's visual identity and design system.
- Reuse existing components and layouts wherever possible.
- Keep the application frontend-only with a working mocked backend.
- Do not introduce unnecessary complexity.
- Do not break existing functionality.
- Ensure all three roles have realistic and complete user flows.
- Add appropriate demo accounts for each role if needed, covering multiple branches.
- Test role switching and verify that users cannot access unauthorized data or modify unauthorized prices.
- Test the complete customer presentation flow, including QR sharing and measurement images.
- Test the recording controls and simulated live transcription.
- Test attendance calendar interactions and monthly navigation.

**Important:** Implement these features end-to-end. Do not just create static UI mockups. The UI, permissions, mock backend, persisted data, and API documentation must all work together consistently.

At the end, provide a concise summary of the implemented changes and any relevant testing results.
